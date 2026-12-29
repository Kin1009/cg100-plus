#!/usr/bin/env python3
"""V210PERF: CG100+'s own memcpy, memset and memcmp (cgos/src/mem.S): the machine code of this build run here instruction by instruction, for every
length from 0 to 80 and some longer ones, at every alignment of both ends. The memory after it is compared with Python's, all of it (no byte
beside may change or be read further than the word it is in), what they return with the standard's; a load or store of a word at an odd address,
which stops the calculator, is a mistake; and a short copy takes no more instructions than the C library's byte by byte.
Prints 'passed N of M'."""
import os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import sizes
B = os.path.join(HERE, '..', 'build-cg')
passed = total = 0


def check(name, ok, what=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or '-v' in sys.argv: print('%s %-34s %s' % ('ok  ' if ok else 'FAIL', name, what))


if not os.path.exists(B + '/cgos.packs'): sys.exit('v210memtest: no build: ./build.sh cgos')
syms, sections = sizes.globals_(B + '/cgos.packs')
BASE, text = sections['.text'][:2]
M32, HOME = 0xffffffff, 0x10000000
s8 = lambda x: x - 256 if x & 128 else x


def run(name, mem, a4, a5, a6, reads):
    """(r0, instructions); reads: the bytes that may be read"""
    r = [0xdead0000 + i for i in range(16)]
    r[4], r[5], r[6], r[15] = a4, a5, a6, HOME
    keep = r[8:]
    def load(p, n, odd=False):
        if p % n and not odd: raise ValueError('reads %d at %x' % (n, p))
        if any(not (lo <= p and p + n <= hi) for lo, hi in [next(((lo, hi) for lo, hi in reads if lo <= p < hi), (0, -1))]): raise ValueError('reads at %x' % p)
        return int.from_bytes(mem[p:p + n], 'big')
    def store(p, v, n):
        if p % n: raise ValueError('writes %d at %x' % (n, p))
        mem[p:p + n] = (v & (1 << 8 * n) - 1).to_bytes(n, 'big')
    pc, t, steps, slot = syms['_' + name], 0, 0, None
    while True:
        o = pc - BASE
        w = text[o] << 8 | text[o + 1]
        steps += 1
        if steps > 9999: raise ValueError('no end')
        a, b, i, top, low = w >> 8 & 15, w >> 4 & 15, w & 255, w >> 12, w & 15
        goto = now = None
        if w == 9: pass
        elif w == 0x000b: goto = 'back'
        elif top == 6 and low in (4, 6): n = 1 if low == 4 else 4; v = load(r[b], n); r[b] += n; r[a] = s8(v) & M32 if n == 1 else v
        elif top == 6 and low == 3: r[a] = r[b]
        elif top == 6 and low == 12: r[a] = r[b] & 255
        elif top == 4 and i == 0xe9: r[0] = load(r[a], 4, True); r[a] += 4
        elif top == 4 and i == 0x10: r[a] = r[a] - 1 & M32; t = r[a] == 0
        elif top == 4 and i in (0x18, 0x28): r[a] = r[a] << (8 if i == 0x18 else 16) & M32
        elif top == 2 and low in (0, 2): store(r[a], r[b], 1 if low == 0 else 4)
        elif top == 2 and low in (4, 6): r[a] -= 1 if low == 4 else 4; store(r[a], r[b], 1 if low == 4 else 4)
        elif top == 2 and low == 8: t = r[a] & r[b] == 0
        elif top == 2 and low == 11: r[a] |= r[b]
        elif top == 1: store(r[a] + 4 * low, r[b], 4)
        elif top == 3 and low == 0: t = r[a] == r[b]
        elif top == 3 and low == 2: t = r[a] >= r[b]
        elif top == 3 and low == 6: t = r[a] > r[b]
        elif top == 3 and low == 12: r[a] = r[a] + r[b] & M32
        elif top == 7: r[a] = r[a] + s8(i) & M32
        elif top == 14: r[a] = s8(i) & M32
        elif top == 0 and i == 0x29: r[a] = int(t)
        elif top == 12 and a == 8: t = r[0] & i == 0
        elif top == 8 and a in (9, 11, 13, 15):
            if bool(t) == (a in (9, 13)):
                if a > 11: goto = pc + 4 + 2 * s8(i)
                else: now = pc + 4 + 2 * s8(i)
            elif a > 11: goto = pc + 4
        elif top == 10: d = w & 4095; goto = pc + 4 + 2 * (d - 4096 if d & 2048 else d)
        else: raise ValueError('%04x at %x' % (w, pc))
        if slot is not None:
            if goto or now: raise ValueError('a branch behind a branch')
            if slot == 'back':
                if r[8:] != keep: raise ValueError('registers')
                return r[0], steps
            pc, slot = slot, None
        elif now is not None: pc = now
        else: pc, slot = pc + 2, goto


R = random.Random(210)
LENGTHS = (*range(0, 81), 95, 96, 97, 127, 128, 131, 255, 256, 259, 792)
def tried(f):
    try: return f()
    except ValueError as e: return str(e)
def copies(n):
    for x in range(4):
        for y in range(4):
            mem = bytearray(R.randbytes(4096)); to, fr = 64 + x, 2048 + y
            want = bytearray(mem); want[to:to + n] = mem[fr:fr + n]
            r, steps = run('memcpy', mem, to, fr, n, [(fr, fr + n)])
            if r != to or mem != want: return 'to %d from %d: %s' % (x, y, 'returns %x' % r if r != to else 'the bytes')
            if steps > 5 * n + 13: return 'to %d from %d: %d instructions' % (x, y, steps)
def sets(n):
    for x in range(4):
        for c in (0, 0xa5, 0x17f, -1):
            mem = bytearray(R.randbytes(2048)); want = bytearray(mem); want[64 + x:64 + x + n] = bytes([c & 255]) * n
            r, steps = run('memset', mem, 64 + x, c & M32, n, [])
            if r != 64 + x or mem != want: return 'at %d, %d' % (x, c)
            if steps > 3 * n + 24: return 'at %d: %d instructions' % (x, steps)
def compares(n):
    for x in range(4):
        for y in range(4):
            for where in (None, *{0, n // 2, n - 1, R.randrange(max(1, n)), R.randrange(max(1, n))}):
                mem = bytearray(R.randbytes(4096)); p, q = 64 + x, 2048 + y
                mem[q:q + n] = mem[p:p + n]
                if where is not None:
                    if not 0 <= where < n: continue
                    mem[q + where] = mem[q + where] + R.randrange(1, 256) & 255
                    if where + 1 < n: mem[q + where + 1] = R.randrange(256)
                a, b, was = bytes(mem[p:p + n]), bytes(mem[q:q + n]), bytes(mem)
                r, steps = run('memcmp', mem, p, q, n, [(p, p + n), (q, q + n)])
                sign = 0 if not r else -1 if r >> 31 else 1
                if sign != (a > b) - (a < b) or mem != was: return '%d and %d, other at %s: %d' % (x, y, where, sign)
for n in LENGTHS:
    for name, f in (('memcpy', copies), ('memset', sets), ('memcmp', compares)):
        why = tried(lambda: f(n))
        check('%s of %d bytes' % (name, n), why is None, why)
print('v210memtest: passed %d of %d' % (passed, total))
sys.exit(passed != total)
