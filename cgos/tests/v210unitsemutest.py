#!/usr/bin/env python3
"""Units in Calculate (V210UNITS) in CG100+ as it is built for the calculator, in the emulator: each sum is typed from HOME, unit by unit
from the list, and the screen must be the simulator's, whose numbers v210unitstest.py checks. The part CGUNITS.CGP is opened, once, by the first unit;
a sum without one opens and reads nothing.
Not published: it needs the emulator and the OS image. CG_V200ANIM_WORK: its folder. Prints 'passed N of M'."""
import scratch
import io, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image
os.environ.setdefault('CG_V200ANIM_WORK', os.path.join(scratch.DIR, 'v210units'))
import v200animemu as A
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.environ.get('SIM', HERE + '/../sim/build/sim')
V = '-v' in sys.argv
passed = total = 0
def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok: print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, str(why)[:400]), flush=True)

if A.missing():
    print('needs: %s' % A.missing())
    print('passed 0 of 1')
    sys.exit(1)
A.build()
s = open(HERE + '/v210unitstest.py').read()                     # (its Keys: what is pressed for a line)
ns = {'re': re, 'HERE': HERE}
exec(s[s.index('def kinds():'):s.index('def screen(')], ns)
Keys = ns['Keys']
def peek(n): return 'peek=%x:4' % A.sym(n)
def peeks(o): return [int(x.replace(' ', ''), 16) for x in re.findall(r'^peek \w+ ((?:\w\w ?)+)', o, re.M)]
st = A.installed('units', {})
def real(i, keys):
    f = os.path.join(A.WORK, 'units_%d.png' % i)
    o = A.drv('load=' + st, 'press=1', 'wait=1500', *[x for k in keys for x in ('press=' + k, 'wait=700')], 'wait=1500', peek('late_units_done'), 'panel=' + f)
    return np.asarray(Image.open(f).convert('RGB')).astype(int) if os.path.exists(f) else None, o
def sim(keys):
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    p = subprocess.run([SIM, '1'] + keys, env=dict(e, SIM_APP='os'), capture_output=True, timeout=60)
    return np.asarray(Image.open(io.BytesIO(p.stdout)).convert('RGB')).astype(int)
def same(a, b):
    """below the status bar, but for the typing cursor"""
    if a is None: return 'no picture'
    a = a[4:220, 6:390]                                     # (the margins round Casio's 384 x 216)
    if a.shape != b.shape: return '%s %s' % (a.shape, b.shape)
    a, b = [x[24:, :378] > 127 for x in (a, b)]
    ys, xs = np.nonzero((a != b).any(2))
    return '' if not len(ys) or (xs.max() - xs.min() < 4 and ys.max() - ys.min() < 28) else '%d pixels, x %d-%d y %d-%d' % (len(ys), xs.min(), xs.max(), ys.min(), ys.max())
L = lambda t, *more: Keys().line(t) + ['EXE'] + list(more)
JOBS = [('5[km/h]*20[min]', L('5[km/h]*20[min]')), ('kinetic energy', L('1/2*3[kg]*(4[m/s])^2')), ('12 V / 4 ohm', L('12[V]/4[ohm]')),
        ('pV = nRT', L('100[kPa]*2.4[dm^3]/({R}*298[K])')), ('photon', L('{h}*{c}/500[nm]')), ('20 degC in K', L('20[degC]>[K]')),
        ('m + s', L('5[m]+3[s]')), ('the Working', L('5[km/h]*20[min]', 'TOOLS', 'OK')), ('Convert to', L('6[J]', 'FORMAT')),
        ('3 figures', L('0.500[kg]*9.81[N/kg]', 'FORMAT', '2')), ('stored and used', Keys().line('20[m]') + ['SHIFT', 'XTT', 'ALPHA', 'XTT', 'EXE', 'ALPHA', 'XTT', 'DIV', '4', 'EXE'])]
with ThreadPoolExecutor(int(os.environ.get('SIM_JOBS', 4))) as ex:
    for (n, k), (im, o), want in zip(JOBS, ex.map(lambda a: real(a[0], a[1][1]), enumerate(JOBS)), ex.map(lambda j: sim(j[1]), JOBS)):
        check(n + ': no crash, the part is open', 'FAULT' not in o and peeks(o)[-1:] and peeks(o)[-1] != 0, o[-300:])
        d = same(im, want)
        check(n + ': as in the simulator', not d, d)
        if d and V and im is not None: [Image.fromarray(x.astype('uint8')).save(HERE + '/out/units_%s_%s.png' % (re.sub(r'\W', '_', n), w)) for x, w in ((im, 'real'), (want, 'sim'))]
im, o = real(99, ['5', 'MUL', '2', '0', 'EXE'])
check('5x20: opens nothing', 'FAULT' not in o and peeks(o)[-1:] == [0], o[-300:])
print('passed %d of %d' % (passed, total))
sys.exit(passed != total)
