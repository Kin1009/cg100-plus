#!/usr/bin/env python3
"""Screen Receiver (Receive): the computer's screen on the calculator. The calculator's own message code (src/recvproto.c, built for the PC
with the sanitizers, tests/recvhost) against the real PC program (tools/screenrecv_pc.py), through a pipe instead of the cable.
Not here: the USB itself, the panel, how fast a calculator is (screenrecv_pc.py --speed says that on a real one)."""
import argparse, os, struct, subprocess, sys, tempfile, threading, time
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import screenrecv_pc as pc

good = total = 0
def check(name, ok, more=''):
    global good, total
    total += 1
    good += bool(ok)
    if not ok:
        print('FAIL', name, more)

tmp = tempfile.TemporaryDirectory()
host = os.path.join(tmp.name, 'recvhost')
subprocess.run(['gcc', '-std=gnu11', '-O1', '-g', '-Wall', '-Wextra', '-Werror', '-Wno-attributes', '-fsanitize=address,undefined',
                '-fno-sanitize-recover=undefined', os.path.join(HERE, 'recvhost', 'recvhost.c'),
                os.path.join(ROOT, 'cgos', 'src', 'recvproto.c'), '-o', host], check=True)

class Pipe:
    def __init__(self, slow=0):
        self.panel = os.path.join(tmp.name, 'panel%d' % id(self))
        self.p = subprocess.Popen([host, self.panel, str(slow)], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        self.sizes = []
    def write(self, data):
        self.sizes.append(len(data))
        self.p.stdin.write(data)
        self.p.stdin.flush()
    def read(self):
        got = os.read(self.p.stdout.fileno(), 16384)
        if not got:
            raise OSError('ended')
        return got
    def close(self):
        pass
    def end(self):
        self.p.stdin.close()
        err = self.p.stderr.read().decode()
        return self.p.wait(), err
    def shown(self):
        l.send('speed', b'1')               # answered after the panel was written
        l.wait_for('speedr')
        return np.fromfile(self.panel, '>u2')

rng = np.random.default_rng(5)
def noise(n=pc.PIXELS): return rng.integers(0, 65536, n, np.uint16).astype('>u2')
def flat(c): return np.full(pc.PIXELS, c, '>u2')

def decode(data, old):
    """The pieces again, written from the description in recvproto.h, slowly"""
    w, out, i, at = np.frombuffer(data, '>u2'), old.copy(), 0, 0
    while i < len(w):
        what, n = int(w[i]) >> 14, (int(w[i]) & 0x3fff) + 1
        i += 1
        if what == 0: out[at:at + n] = w[i:i + n]; i += n
        if what == 1: out[at:at + n] = w[i]; i += 1
        if what < 3: at += n
    assert at <= pc.PIXELS
    return out

# --- the PC's pieces, read back by the description
pairs = [('noise', noise(), noise()), ('flat', flat(5), flat(7)), ('first pixel', flat(5), flat(5)), ('last pixel', flat(5), flat(5))]
pairs[2][2][0] = 9
pairs[3][2][-1] = 9
for p in (0.001, 0.02, 0.3, 0.5, 0.9):
    a = noise() & 3
    b = np.where(rng.random(pc.PIXELS) < p, noise() & 3, a).astype('>u2')
    pairs.append(('mixed %g' % p, a, b))
for name, first, rest in pc.speed_scenes():
    pairs.append((name, first, rest[0]))
for name, a, b in pairs:
    check('pieces %s' % name, (decode(pc.encode(b, a), a) == b).all())
    check('pieces %s, whole' % name, (decode(pc.encode(b), flat(1)) == b).all())
check('nothing changed', pc.encode(flat(3), flat(3)) == b'')
check('one colour is small', len(pc.encode(flat(3))) < 32)
check('noise is not much more than its pixels', len(pc.encode(noise())) < 2 * pc.PIXELS + 32)

# --- to the calculator's code and onto the panel
c = Pipe(); l = pc.Link(c)
flags = l.hello()
check('info', flags == 7, flags)
def send(n, new, old):
    l.send('area', pc.area(n, new, old))
    back = l.wait_for('ready')
    return struct.unpack('>HHII', back)[:2] if back else None
check('the waiting page asks for the picture again', send(1, flat(1), None) == (1, 1))
check('changes alone are not enough then', send(2, flat(2), flat(1)) == (2, 1))
check('a whole one is', send(3, flat(2), None) == (3, 0))
old = flat(2)
for name, a, b in pairs:
    check('panel: %s before' % name, send(4, a, old) == (4, 0) and (c.shown() == a).all())
    check('panel: %s' % name, send(5, b, a) == (5, 0) and (c.shown() == b).all())
    old = b
# nonsense: answered, never followed
for name, data in (('too long', struct.pack('>HHHH', 6, 1, 0x7fff, 5) * 1 + struct.pack('>HH', 0x7fff, 5) * 8), ('cut off', struct.pack('>HHHH', 6, 0, 0x00ff, 5)),
                   ('odd', struct.pack('>HHHHB', 6, 0, 0x4000, 5, 1)), ('not whole', struct.pack('>HHHH', 6, 1, 0x4000, 5))):
    l.send('area', data)
    back = l.wait_for('ready')
    check('nonsense, %s: again' % name, back and struct.unpack('>HHII', back)[:2] == (6, 1), back)
    check('nonsense, %s: whole mends it' % name, send(7, old, None) == (7, 0) and (c.shown() == old).all())
l.send('area', b'\0')
l.send('other', bytes(777))
check('a message of others in between', send(8, flat(9), old) == (8, 0) and (c.shown() == 9).all())
l.send('speed', bytes(100000))
back = l.wait_for('speedr')
check('speed', back and struct.unpack('>II', back)[0] == 100000)
new = noise()
l.send('frame', new.tobytes())
check('the first version\'s picture', (c.shown() == new).all())
check('no message fills its last packet', all(s % 512 for s in c.sizes), [s for s in c.sizes if not s % 512])
for n in range(200, 260):                   # whatever the length
    check('packet', (pc.HEAD.size + len(pc.area(0, np.concatenate([noise(n), flat(0)[n:]]), flat(0)))) % 512)
l.on = False
l.send('bye')
code, err = c.end()
check('the end, nothing wrong seen by the sanitizers', code == 0, err[-600:])

# --- the program's own loop: a slow calculator gets fewer pictures, the last one is right, nothing piles up
class Args: fps = 60
c = Pipe(3000); l = pc.Link(c)
flags = l.hello()
newest, most = pc.Newest(), [0]
class Watch(pc.Sender):
    def send(self, pic):
        super().send(pic)
        most[0] = max(most[0], len(self.waiting))
pc_sender, pc.Sender = pc.Sender, Watch
pics = [noise() for _ in range(40)] + [flat(0x1234)]
def feed():
    for p in pics:
        newest.put(p)
        time.sleep(0.02)
    time.sleep(1.5)
    l.came.put(('srecv_stop', b''))
threading.Thread(target=feed, daemon=True).start()
sys.stdout.flush()
save, sys.stdout = sys.stdout, open(os.devnull, 'w')
pc.stream(l, flags, Args, newest)
sys.stdout = save
pc.Sender = pc_sender
check('slow: the last picture is there', (c.shown() == 0x1234).all())
check('slow: some were left out', len([s for s in c.sizes if s > 100000]) < len(pics), len(c.sizes))
check('slow: never more than two on the way', most[0] == 2, most)
check('quiet: a sign of life', c.sizes[-2] == pc.HEAD.size + 4, c.sizes[-3:])
l.on = False
l.send('bye')
check('slow: the end', c.end()[0] == 0)

# --- BACK on the calculator
c = Pipe(-1); l = pc.Link(c)
s = pc.Sender(l, l.hello())
s.answers(2)
check('BACK there ends it here', s.over == 'The calculator ended it.', s.over)
l.on = False

# --- --speed
c = Pipe(); l = pc.Link(c)
save, sys.stdout = sys.stdout, open(os.devnull, 'w')
text = pc.speed(l, l.hello())
sys.stdout = save
check('--speed: a line for each', text.count('KB/s on the calculator') == 3 and all(n in text for n, _, _ in pc.speed_scenes()), text)
l.on = False
l.send('bye')
check('--speed: the end', c.end()[0] == 0)

# --- pictures: shape and colours
from PIL import Image
img = Image.new('RGB', (1920, 1200), (255, 0, 0))
for scale, corner in (('fit', 0), ('fill', 0xf800), ('stretch', 0xf800)):
    p = pc.to_rgb565(np.asarray(pc.shrink(img, scale))).reshape(pc.H, pc.W)
    check('scale %s' % scale, p[0, 0] == corner and p[112, 198] == 0xf800, hex(p[0, 0]))
check('colours', [int(v) for v in pc.to_rgb565(np.array([[[0, 255, 0], [0, 0, 255], [8, 4, 8]]], np.uint8))] == [0x07e0, 0x1f, 0x0821])

print('v210recvtest: passed %d of %d' % (good, total))
sys.exit(good != total)
