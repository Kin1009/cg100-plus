#!/usr/bin/env python3
"""The top bar as a new CG100+ has it (Kin): Top Bar on Light Tint and Hide on Scroll on (src/settings.c, settings_default_topbar), and what
this version adds to src/topbar.c: a flag theme's stripes stay whole on it. The rest of the bar is in v200dimtest's parts bar and hide.
    tests/topbartest.py [-v]          Prints 'passed N of M'."""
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

def run(keys, app='calc', theme='Light', store=None, vanilla=False, **more):
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    env.update(SIM_APP=app, SIM_STORE=store or scratch.tempfile.mkdtemp(), SIM_PANEL='1', SIM_FULLDEF='1', SIM_THEME=theme, SIM_NEWBAR='1')
    env.update({k: str(v) for k, v in more.items()})
    if vanilla: env['SIM_VANILLA'] = '1'
    p = subprocess.run([SIM] + keys.split(), capture_output=True, timeout=120, env=env)
    return Image.open(io.BytesIO(p.stdout)).convert('RGB') if p.stdout else None

HIST = '1 PLUS 2 EXE SQRT 8 EXE 7 MUL 6 EXE SIN 3 0 RPAR EXE'
UP = HIST + ' UP UP UP'
def bar(im): return im.crop((0, 0, 396, 23))
def colours(im, y0, y1): return {im.getpixel((x, y)) for x in range(396) for y in range(y0, y1)}

new, solid = run(HIST), run(HIST, SIM_TOPBAR=0, SIM_BARHIDE=0)
check('new: the history shows under the bar', new and len(colours(new, 0, 21)) > len(colours(solid, 0, 21)))
check('new: the same as Light Tint chosen', bar(new).tobytes() == bar(run(HIST, SIM_TOPBAR=1)).tobytes() != bar(run(HIST, SIM_TOPBAR=2)).tobytes())
a, b = run(UP), run(UP, SIM_BARHIDE=0)
check('new: the bar goes while the history is looked through', bar(a).tobytes() != bar(b).tobytes() and a.crop((0, 23, 396, 224)).tobytes() == b.crop((0, 23, 396, 224)).tobytes())
check('new: SHIFT brings it back', bar(run(UP + ' SHIFT')).tobytes() == bar(run(UP + ' SHIFT', SIM_BARHIDE=0)).tobytes())
check('the + off: solid', bar(run(HIST, vanilla=True)).tobytes() == bar(run(HIST, vanilla=True, SIM_TOPBAR=0, SIM_BARHIDE=0)).tobytes())
st = scratch.tempfile.mkdtemp()
run('TAN DOWN DOWN DOWN DOWN OK ' + 'UP ' * 6 + 'OK UP OK', app='os', store=st)          # (System > Display Settings > Top Bar: Solid)
check('System: Solid (Casio) is saved', bar(run(HIST, store=st)).tobytes() == bar(solid).tobytes())
for t in ('Trans', 'Lesbian', 'Bi', 'Pride'):          # (Nonbinary's bars are the flag, with no stripes)
    c, d = run(HIST, theme=t), run(HIST, theme=t, SIM_TOPBAR=0)
    check('%s: the flag under the bar is whole' % t, c.crop((0, 21, 396, 23)).tobytes() == d.crop((0, 21, 396, 23)).tobytes())
    check('%s: the page is the same' % t, c.crop((0, 23, 396, 224)).tobytes() == d.crop((0, 23, 396, 224)).tobytes())
print('passed %d of %d' % (passed, total))
