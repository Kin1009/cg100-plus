package main

// V103PERF: how long a key takes (tests/v103perfemu.py). Casio's OS and CG100+ run from a PRIVATE flash dump (never in this repo).
// Steps, in order:
//   load=STATE  poke=ADDR:HEX  press=KEY  down=KEY  up=KEY  wait=MS  panel=PNG
//   at=NAME:ADDR               from here on every time ADDR is reached is noted as NAME, with its time
//   key=KEY:DOWN:MS            the key down for DOWN ms, looked at for MS from its press: one line KEY (below)
//   see=NAME:MS                the same without a key
//   prof=N                     in those, a call stack every N slices (0: none), written as PROF lines: count and addresses
// KEY's line: first, last: ms from the press to the first and the last change of the panel; busy: to the end of the last stretch of
// work of over 0.3 ms; awake: ms the processor worked; bursts: the changes of the panel (2 ms without one between), their first ms
import (
	"cg50emu"
	"fmt"
	"image"
	"image/png"
	"os"
	"sort"
	"strconv"
	"strings"
)

const ips = 45_000_000
const slice = 450 // cycles: 10 us at the OS's clock

type note struct {
	name string
	at   uint64
}

var notes []note
var prof int
var stacks = map[string]int{}

func cycles(e *cg50emu.Emulator, ms int) uint64 { return e.InstrPerSecond() / 1000 * uint64(ms) }

func run(e *cg50emu.Emulator, ms int) {
	for i := 0; i < ms && e.Fault() == ""; i += 10 {
		e.Step(int(cycles(e, min(10, ms-i))))
	}
}

func panel(e *cg50emu.Emulator, path string) {
	img := image.NewRGBA(image.Rect(0, 0, cg50emu.PanelWidth, cg50emu.PanelHeight))
	e.FramebufferRGBA(img.Pix)
	f, _ := os.Create(path)
	png.Encode(f, img)
	f.Close()
}

func watch(e *cg50emu.Emulator, name string, total int, upAt int, up func()) {
	notes = notes[:0]
	t0 := e.Cycles()
	at := func(c uint64) float64 { return float64(c-t0) * 1000 / float64(e.InstrPerSecond()) }
	awake, stretch, begun := uint64(0), uint64(0), uint64(0)
	first, last, busy, gap := -1., -1., 0., -100.
	bursts := []string{}
	px := e.FrameGen() >> 1
	px0, n := px, 0
	for e.Cycles()-t0 < cycles(e, total) && e.Fault() == "" {
		if upAt >= 0 && e.Cycles()-t0 >= cycles(e, upAt) {
			up()
			upAt = -1
		}
		c0, x0 := e.Cycles(), e.Executed()
		e.Step(slice)
		dx := e.Executed() - x0
		awake += dx
		if dx == 0 {
			stretch = 0
		} else {
			if stretch == 0 {
				begun = c0
			}
			stretch += dx
			if e.Cycles()-begun > cycles(e, 1)*3/10 {
				busy = at(e.Cycles())
			}
			if n++; prof > 0 && n%prof == 0 {
				s := []string{}
				for _, f := range e.CallStack(24) {
					s = append(s, fmt.Sprintf("%x", f.PC))
				}
				stacks[strings.Join(s, " ")]++
			}
		}
		if p := e.FrameGen() >> 1; p != px {
			px = p
			t := at(e.Cycles())
			if first < 0 {
				first = t
			}
			if t-gap > 2 {
				bursts = append(bursts, fmt.Sprintf("%.1f", t))
			}
			last, gap = t, t
		}
	}
	fmt.Printf("KEY %s first=%.2f last=%.2f busy=%.2f awake=%.2f pixels=%d bursts=%s", name, first, last, busy,
		float64(awake)*1000/float64(e.InstrPerSecond()), px-px0, strings.Join(bursts, ","))
	for _, m := range notes {
		fmt.Printf(" %s=%.2f", m.name, at(m.at))
	}
	fmt.Println()
	if prof > 0 {
		k := []string{}
		for s := range stacks {
			k = append(k, s)
		}
		sort.Slice(k, func(a, b int) bool { return stacks[k[a]] > stacks[k[b]] })
		for _, s := range k {
			fmt.Printf("PROF %d %s\n", stacks[s], s)
		}
		stacks = map[string]int{}
	}
}

func main() {
	flash, err := os.ReadFile(os.Args[1])
	if err != nil {
		panic(err)
	}
	e := cg50emu.NewEmulator(flash)
	num := func(s string) uint32 { a, _ := strconv.ParseUint(s, 16, 32); return uint32(a) }
	for _, s := range os.Args[2:] {
		k, v, _ := strings.Cut(s, "=")
		a, b, _ := strings.Cut(v, ":")
		n, _ := strconv.Atoi(b)
		row, col, isKey := cg50emu.CG100Key(a)
		if !isKey && (k == "press" || k == "down" || k == "up" || k == "key") {
			panic("no key " + v)
		}
		switch k {
		case "load":
			st, err := os.ReadFile(v)
			if err == nil {
				err = e.Resume(st)
			}
			if err != nil {
				panic(err)
			}
			e.SetInstrPerSecond(ips)
		case "at":
			e.SetBreakpointCondition(e.AddBreakpoint(num(b)), func(r *cg50emu.Regs) bool {
				if n := len(notes); n == 0 || notes[n-1].name != a || r.Cycles-notes[n-1].at > 9000 {
					notes = append(notes, note{a, r.Cycles})
				}
				return false
			})
		case "press":
			e.InjectKey(row, col)
		case "down":
			e.KeyDown(row, col)
		case "up":
			e.KeyUp(row, col)
		case "wait":
			n, _ = strconv.Atoi(v)
			run(e, n)
		case "prof":
			prof, _ = strconv.Atoi(v)
		case "see":
			watch(e, a, n, -1, nil)
		case "key":
			d, m, _ := strings.Cut(b, ":")
			dn, _ := strconv.Atoi(d)
			mn, _ := strconv.Atoi(m)
			e.KeyDown(row, col)
			watch(e, a, mn, dn, func() { e.KeyUp(row, col) })
		case "panel":
			panel(e, v)
		case "poke":
			buf := []byte{}
			for i := 0; i+1 < len(b); i += 2 {
				buf = append(buf, byte(num(b[i:i+2])))
			}
			if _, err := e.WriteMemory(num(a), buf, false); err != nil {
				fmt.Println("poke", a, err)
			}
		default:
			panic("step " + s)
		}
		if f := e.Fault(); f != "" {
			fmt.Println("FAULT", f)
			return
		}
	}
}
