#!/usr/bin/env python3
"""Display Settings > Top Bar (src/calc.c, theme_glass_* in src/theme.c): the status bar over Calculate's history.
    tests/topbartest.py [-v]
Casio: solid, as with the + off. See-Through: the history runs on under the bar, whose text stays. Auto-Hide (the
first choice): see-through, and off while the history is looked through, but for SHIFT. Prints 'passed N of M'."""
import scratch
import io, os, subprocess, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
SIM = os.environ.get('THEME_SIM', '../sim/build/sim')
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info))

def run(keys, app='calc', theme='Light', store=None, vanilla=False):
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    env.update(SIM_APP=app, SIM_STORE=store or scratch.tempfile.mkdtemp(), SIM_PANEL='1', SIM_FULLDEF='1', SIM_THEME=theme)
    if vanilla: env['SIM_VANILLA'] = '1'
    p = subprocess.run([SIM] + keys.split(), capture_output=True, timeout=120, env=env)
    return Image.open(io.BytesIO(p.stdout)).convert('RGB') if p.stdout else None

HIST = '1 PLUS 2 EXE SQRT 8 EXE 7 MUL 6 EXE SIN 3 0 RPAR EXE'
UP = HIST + ' UP UP UP'
def setting(downs):                             # System > Display Settings > Top Bar, the last row
    st = scratch.tempfile.mkdtemp()
    run('TAN DOWN DOWN DOWN DOWN OK UP OK%s OK' % (' DOWN' * downs), app='os', store=st)
    return st
def bar(im): return im.crop((0, 0, 396, 23))
def plain(im): return bar(im).getpixel((250, 12)) == (0, 0, 0)          # (the bar's black left of the battery)
def clear(im): p = bar(im).getpixel((250, 12)); return 40 < p[1] < 130  # (grey: the white page through it)

auto, see, casio = setting(0), setting(1), setting(2)
for name, st in (('Auto-Hide', auto), ('See-Through', see)):
    a = run(HIST, store=st)
    check('%s: the bar is see-through at the input line' % name, a and clear(a), a and a.getpixel((250, 12)))
    check('%s: something of the history under it' % name, a and len({a.getpixel((x, y)) for x in range(200, 396) for y in range(23)}) > 2 and
          any(a.getpixel((x, y)) == (0, 0, 0) for x in range(300, 390) for y in range(1, 20)))
a = run(HIST, store=casio)
check('Casio: solid', a and plain(a))
check('Casio: as with the + off', a and bar(a).tobytes() == bar(run(HIST, vanilla=True)).tobytes())
check('the + off: solid, whatever is saved', plain(run(HIST, store=see, vanilla=True)))
b = run(UP, store=auto)
check('Auto-Hide: off while looking through the history', b and not plain(b) and not clear(b), b and b.getpixel((250, 12)))
check('Auto-Hide: SHIFT brings it', clear(run(UP + ' SHIFT', store=auto)))
check('Auto-Hide: back at the input line', clear(run(UP + ' DOWN DOWN DOWN', store=auto)))
check('See-Through: stays while looking', clear(run(UP, store=see)))
for theme in ('Femboy', 'Femboy Dark', 'Dark', 'Nonbinary'):
    a, c = run(HIST, theme=theme, store=see), run(HIST, theme=theme, store=casio)
    check('%s: see-through differs from solid on the bar alone' % theme,
          a and c and bar(a).tobytes() != bar(c).tobytes() and a.crop((0, 23, 396, 224)).tobytes() == c.crop((0, 23, 396, 224)).tobytes())
print('passed %d of %d' % (passed, total))
