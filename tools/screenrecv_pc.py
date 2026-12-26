#!/usr/bin/env python3
"""The computer's screen on a CG100+ calculator: the computer's end of Link > Screen Receiver (Receive).

    pip install pyusb mss pillow numpy        (and libusb: "brew install libusb", "apt install libusb-1.0-0", Windows: Zadig)
    python3 tools/screenrecv_pc.py            the main screen, until Ctrl+C or BACK on the calculator
    python3 tools/screenrecv_pc.py --speed    how fast the cable and the calculator are: a table, also in screenrecv_speed.txt

Only what changed is sent, at most two pictures are on their way, and the next one is always the newest: a slow moment costs
pictures, never delay. The messages are described in cgos/src/recvproto.h.
"""
import argparse
import queue
import struct
import sys
import threading
import time

import numpy as np

W, H = 396, 224
PIXELS = W * H
MOST = 16384                    # pixels a piece can have
HEAD = struct.Struct("<III16s16s")
VERSION = 0x100
WHOLE = 1
AREAS, SPEED = 1 | 2, 4         # "info"'s flags
ON_THE_WAY = 2
EVERY = 1.0                     # seconds: something is said at least this often


def message(kind, data=b""):
    return HEAD.pack(VERSION, len(data), 0, b"cg", kind.encode()) + data


# --- Pictures ------------------------------------------------------------------------------------

def to_rgb565(rgb):
    """224 x 396 x 3 bytes -> the calculator's pixels, big-endian, in one row"""
    a = rgb.reshape(-1, 3).astype(np.uint16)
    return ((a[:, 0] >> 3) << 11 | (a[:, 1] >> 2) << 5 | a[:, 2] >> 3).astype(">u2")


def encode(new, old=None):
    """The pieces that make new out of old (None: whatever is there)"""
    keep = np.zeros(PIXELS, bool) if old is None else new == old
    if keep.all():
        return b""
    cut = np.ones(PIXELS, bool)
    cut[1:] = (keep[1:] != keep[:-1]) | (~keep[1:] & (new[1:] != new[:-1]))
    cut[::MOST] = True          # no piece is longer than its count can say
    at = np.flatnonzero(cut)
    n = np.diff(at, append=PIXELS)
    # a short run or gap costs more than its pixels
    what = np.where(keep[at], np.where(n >= 3, 2, 0), np.where(n >= 4, 1, 0))
    first = np.ones(len(at), bool)
    first[1:] = (what[1:] != 0) | (what[:-1] != 0) | (at[1:] % MOST == 0)
    at, what = at[first], what[first]
    n = np.diff(at, append=PIXELS)
    if what[-1] == 2:
        at, what, n = at[:-1], what[:-1], n[:-1]
    words = 1 + np.where(what == 0, n, np.where(what == 1, 1, 0))
    where = np.cumsum(words) - words
    out = np.empty(int(words.sum()), ">u2")
    out[where] = what << 14 | (n - 1)
    one = what == 1
    out[where[one] + 1] = new[at[one]]
    lit = what == 0
    if lit.any():
        a, c, w = at[lit], n[lit], where[lit] + 1
        step = np.arange(int(c.sum())) - np.repeat(np.cumsum(c) - c, c)
        out[np.repeat(w, c) + step] = new[np.repeat(a, c) + step]
    return out.tobytes()


def area(number, new, old=None):
    data = struct.pack(">HH", number & 0xffff, WHOLE if old is None else 0) + encode(new, old)
    # a message must not end with a full USB packet: 0xC000 is a piece that says nothing
    return data + b"\xc0\x00" if (HEAD.size + len(data)) % 512 == 0 else data


def shrink(img, scale):
    from PIL import Image
    w, h = img.size
    how = (lambda k: Image.BOX if k <= 0.5 else Image.BILINEAR)
    if scale == "stretch":
        return img.resize((W, H), how(min(W / w, H / h)))
    k = (min if scale == "fit" else max)(W / w, H / h)
    if scale == "fill":
        cw, ch = W / k, H / k
        box = ((w - cw) / 2, (h - ch) / 2, (w + cw) / 2, (h + ch) / 2)
        return img.resize((W, H), how(k), box=box)
    nw, nh = max(1, round(w * k)), max(1, round(h * k))
    out = Image.new("RGB", (W, H))
    out.paste(img.resize((nw, nh), how(k)), ((W - nw) // 2, (H - nh) // 2))
    return out


# --- The cable -----------------------------------------------------------------------------------

class Usb:
    """write(bytes), read() -> bytes, b"" when nothing came"""
    def __init__(self, which=None):
        try:
            import usb.core
            import usb.util
        except ImportError:
            raise SystemExit("PyUSB is missing: pip install pyusb")
        self.core, self.util = usb.core, usb.util
        try:
            found = list(usb.core.find(find_all=True, idVendor=0x07cf))
        except usb.core.NoBackendError:
            raise SystemExit("libusb is missing (macOS: brew install libusb, Linux: apt install libusb-1.0-0, Windows: Zadig)")
        for dev in found:
            if which and "%d:%d" % (dev.bus, dev.address) != which:
                continue
            for cfg in dev:
                for face in cfg:
                    if (face.bInterfaceClass, face.bInterfaceSubClass) == (0xff, 0x77):
                        self.dev, self.face = dev, face.bInterfaceNumber
                        ends = [e.bEndpointAddress for e in face]
                        self.out = [e for e in ends if e < 0x80][0]
                        self.back = [e for e in ends if e >= 0x80][0]
                        usb.util.claim_interface(dev, self.face)
                        return
        raise SystemExit("No calculator found. On it, open Link, Screen Receiver (Receive), and plug in the cable.")

    def write(self, data):
        self.dev.write(self.out, data, timeout=5000)

    def read(self):
        try:
            return bytes(self.dev.read(self.back, 16384, timeout=200))
        except self.core.USBTimeoutError:
            return b""

    def close(self):
        self.util.release_interface(self.dev, self.face)
        self.util.dispose_resources(self.dev)


class Link:
    """Messages over a cable. A thread of its own reads: the calculator may be answering while we still write"""
    def __init__(self, cable):
        self.cable, self.came, self.on = cable, queue.Queue(), True
        self.thread = threading.Thread(target=self._read, daemon=True)
        self.thread.start()

    def _read(self):
        buf = b""
        try:
            while self.on:
                buf += self.cable.read()
                while len(buf) >= HEAD.size:
                    version, size, _, app, kind = HEAD.unpack_from(buf)
                    if version != VERSION:
                        raise OSError("not a message")
                    if len(buf) < HEAD.size + size:
                        break
                    if app.rstrip(b"\0") in (b"cg", b"scrn"):
                        self.came.put((kind.rstrip(b"\0").decode("ascii", "replace"), buf[HEAD.size:HEAD.size + size]))
                    buf = buf[HEAD.size + size:]
        except Exception as e:
            if self.on:
                self.came.put(("lost", str(e).encode()))

    def send(self, kind, data=b""):
        self.cable.write(message(kind, data))

    def get(self, wait):
        """The next message, or None"""
        try:
            return self.came.get(timeout=wait) if wait > 0 else self.came.get_nowait()
        except queue.Empty:
            return None

    def wait_for(self, kind, wait=5.0):
        end = time.monotonic() + wait
        while (left := end - time.monotonic()) > 0:
            m = self.get(left)
            if m and m[0] == kind:
                return m[1]
            if m and m[0] in ("lost", "srecv_stop"):
                break
        return None

    def hello(self):
        self.send("srecv")
        data = self.wait_for("info")
        if data is None or len(data) < 8:
            raise SystemExit("The calculator doesn't answer. On it, open Link, Screen Receiver (Receive).")
        w, h, form, flags = struct.unpack_from("<HHHH", data)
        if (w, h, form) != (W, H, 0):
            raise SystemExit("The calculator wants pictures this program can't make (%d x %d, %d)" % (w, h, form))
        return flags

    def close(self):
        self.on = False
        self.thread.join(1)
        self.cable.close()


# --- Streaming -----------------------------------------------------------------------------------

class Newest:
    """The last picture taken: the ones nobody was ready for are gone"""
    def __init__(self):
        self.lock, self.pic = threading.Condition(), None

    def put(self, pic):
        with self.lock:
            self.pic = pic
            self.lock.notify()

    def get(self, wait):
        with self.lock:
            if self.pic is None:
                self.lock.wait(wait)
            pic, self.pic = self.pic, None
            return pic


def take_pictures(newest, args, stop):
    try:
        import mss
        from PIL import Image
        with mss.mss() as sct:
            if not 0 <= args.monitor < len(sct.monitors):
                raise ValueError("--monitor: 0 (all) to %d" % (len(sct.monitors) - 1))
            due = time.monotonic()
            while not stop.is_set():
                shot = sct.grab(sct.monitors[args.monitor])
                img = shrink(Image.frombytes("RGB", shot.size, shot.bgra, "raw", "BGRX"), args.scale)
                newest.put(to_rgb565(np.asarray(img)))
                due = max(due + 1 / args.fps, time.monotonic())
                stop.wait(due - time.monotonic())
    except ImportError as e:
        newest.put(SystemExit("%s is missing: pip install mss pillow" % e.name))
    except Exception as e:
        newest.put(SystemExit("Can't take pictures of the screen: %s" % e))


class Sender:
    """Pictures to the calculator, changes only"""
    def __init__(self, link, flags):
        self.link, self.areas = link, (flags & AREAS) == AREAS
        self.there = None               # what the calculator has once all that was sent is shown
        self.number = self.shown = self.bytes = 0
        self.waiting = []               # numbers on their way
        self.last = 0.0
        self.over = None

    def answers(self, wait=0.0):
        while m := self.link.get(wait):
            wait = 0.0
            kind, data = m
            if kind == "ready" and len(data) >= 4:
                number, state = struct.unpack_from(">HH", data)
                if number in self.waiting:
                    self.waiting = self.waiting[self.waiting.index(number) + 1:]
                if state:
                    self.there = None   # it needs a whole one
                else:
                    self.shown += 1
            elif kind == "info":
                self.there = None
            elif kind in ("srecv_stop", "lost"):
                self.over = "The calculator ended it." if kind == "srecv_stop" else "The cable is out (%s)." % data.decode()

    def free(self):
        return len(self.waiting) < ON_THE_WAY

    def send(self, pic):
        """pic None: only a sign of life"""
        now = time.monotonic()
        if not self.areas:              # the first version of the calculator's side: whole pictures
            if pic is not None:
                self.link.send("frame", pic.tobytes())
                self.shown += 1
                self.bytes += 2 * PIXELS
            return
        if pic is None:
            data = struct.pack(">HH", self.number & 0xffff, 0)
        else:
            if self.there is not None and np.array_equal(pic, self.there):
                return
            data = area(self.number, pic, self.there)
            self.there = pic
        self.waiting.append(self.number & 0xffff)
        self.number += 1
        self.link.send("area", data)
        self.bytes += len(data)
        self.last = now


def stream(link, flags, args, newest):
    s = Sender(link, flags)
    held, told, shown, sent = None, time.monotonic(), 0, 0
    while not s.over:
        s.answers(0.0 if s.free() else 0.05)
        if s.free():
            pic = newest.get(0.02)
            if isinstance(pic, BaseException):
                raise pic
            if pic is not None:
                held = pic
            if pic is not None or (s.there is None and held is not None):
                s.send(held)
            elif time.monotonic() - s.last > EVERY:
                s.send(None)
        now = time.monotonic()
        if now - told >= 2:
            print("\r%5.1f pictures/s %7.0f KB/s  " % ((s.shown - shown) / (now - told), (s.bytes - sent) / (now - told) / 1024),
                  end="", flush=True)
            told, shown, sent = now, s.shown, s.bytes
    print("\n" + s.over)


# --- --speed -------------------------------------------------------------------------------------

def speed_scenes():
    """name, first picture, the ones after it"""
    rng = np.random.default_rng(1)
    noise = lambda: rng.integers(0, 65536, PIXELS, np.uint16).astype(">u2")
    flat = lambda c: np.full(PIXELS, c, ">u2")
    page = np.full((H + 200, W), 0xffff, ">u2")
    for y in range(4, H + 190, 14):             # lines of something like text
        page[y:y + 9, 8:300] = np.where(rng.random((9, 292)) < 0.35, 0, 0xffff)
    small = []
    for i in range(20):
        p = flat(0xffff).reshape(H, W)
        p[100:112, 20 + 8 * i:26 + 8 * i] = 0
        small.append(p.reshape(-1))
    part = []
    base = flat(0xffff)
    for i in range(12):
        p = base.copy().reshape(H, W)
        p[60:150, 100:260] = noise()[:90 * 160].reshape(90, 160)
        part.append(p.reshape(-1))
    return [("every pixel new", flat(0), [noise() for _ in range(8)]),
            ("one colour", flat(0), [flat(0xf800 if i & 1 else 0x001f) for i in range(16)]),
            ("scrolling text", page[:H].reshape(-1), [page[4 * i:4 * i + H].reshape(-1) for i in range(1, 17)]),
            ("video 160 x 90", base, part),
            ("typing", flat(0xffff), small)]


def speed(link, flags):
    lines = []

    def say(s):
        print(s, flush=True)
        lines.append(s)

    if not flags & SPEED:
        raise SystemExit("This CG100+ has no speed test: it needs the newer Screen Receiver (Receive).")
    say("CG100+ Screen Receiver (Receive): speed")
    say("\nThe cable alone")
    for size in (1000, 16000, 177000):
        t, us, n = time.monotonic(), 0, 8
        for _ in range(n):
            link.send("speed", bytes(size))
            back = link.wait_for("speedr")
            if back is None:
                raise SystemExit("No answer in the speed test")
            us += struct.unpack(">II", back)[1]
        t = time.monotonic() - t
        say("%7d bytes  %7.0f KB/s on the calculator, %7.0f KB/s with the way there and back"
            % (size, size * n / 1024 / max(us / 1e6, 1e-9), size * n / 1024 / t))
    say("\nPictures            KB each   reading ms   rest ms   pictures/s")
    for name, first, rest in speed_scenes():
        old, reading, work, size, t = None, 0, 0, 0, 0.0
        tries, i = 0, 0
        pics = [first] + rest
        while i < len(pics):
            data = area(i, pics[i], old)
            t0 = time.monotonic()
            link.send("area", data)
            back = link.wait_for("ready")
            took = time.monotonic() - t0
            if back is None:
                raise SystemExit("No answer in the speed test")
            _, state, a, b = struct.unpack(">HHII", back)
            if state:                   # it was still on its waiting page
                old, tries = None, tries + 1
                if tries > 50:
                    raise SystemExit("The calculator refuses the pictures")
                time.sleep(0.05)
                continue
            if i and old is not None:
                reading, work, size, t = reading + a, work + b, size + len(data), t + took
            old = pics[i]
            i += 1
        n = len(rest)
        say("%-18s %8.1f %12.1f %9.1f %12.1f" % (name, size / n / 1024, reading / n / 1000, work / n / 1000, n / t))
    return "\n".join(lines) + "\n"


def main():
    p = argparse.ArgumentParser(description="The computer's screen on a CG100+ calculator (Link, Screen Receiver (Receive))")
    p.add_argument("--fps", type=float, default=30, help="pictures a second at most (30)")
    p.add_argument("--monitor", type=int, default=1, help="0 all, 1 the main one (1)")
    p.add_argument("--scale", choices=["fit", "fill", "stretch"], default="fit")
    p.add_argument("--device", help="bus:address, with several calculators")
    p.add_argument("--speed", action="store_true", help="the speed test instead")
    args = p.parse_args()
    if args.fps <= 0:
        p.error("--fps must be above 0")
    link, stop = Link(Usb(args.device)), threading.Event()
    try:
        flags = link.hello()
        if args.speed:
            text = speed(link, flags)
            with open("screenrecv_speed.txt", "w") as f:
                f.write(text)
            print("\nSaved in screenrecv_speed.txt")
        else:
            newest = Newest()
            threading.Thread(target=take_pictures, args=(newest, args, stop), daemon=True).start()
            print("The screen is on the calculator. Ctrl+C here or BACK there ends it.")
            stream(link, flags, args, newest)
    except KeyboardInterrupt:
        print()
    finally:
        stop.set()
        try:
            link.send("srecv_stop")
        except Exception:
            pass
        link.close()


if __name__ == "__main__":
    sys.exit(main())
