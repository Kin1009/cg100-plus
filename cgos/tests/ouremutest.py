r"""OUREMU: a suite of ours (Kin1009's branch), not one of the owner's: the calculator's own build against the simulator.
    tests/ouremutest.py [-v] [--keep DIR]      needs CG100_EMU, CG100_EMU_IMG, CG100_EMU_STORE; CG100_G3A=path: another build
CGOS.g3a (the SH-4 code) runs in the calculator emulator on Casio's OS, started from Add-ins as on the calculator; the
same keys go into the PC simulator. After every step the two screens must be the same, pixel for pixel, except the
battery's level (the emulator has a full one). A cursor blinks on the calculator and the simulator's stays on, so each
step has PHASES pictures a little apart and one of them must be the simulator's. So what the other suites check
in the simulator holds for the calculator's compiler, byte order and double arithmetic too.
It does not check speed, power, the real keyboard or flash: only a calculator shows those.

The emulator, the OS image and the storage hold Casio's code, so none is in the repo: without them nothing is counted
("skipped"). The driver is a Go test program (TestApp) that takes IMG, STORE, SHOT and DO, one picture after each step."""
import glob, io, os, shutil, subprocess, sys, tempfile
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.environ.get('COST_SIM', os.path.join(HERE, '../sim/build/sim'))
G3A = os.environ.get('CG100_G3A', os.path.join(HERE, '..', 'CGOS.g3a'))
V = '-v' in sys.argv
NEED = {'CG100_EMU': 'the driver', 'CG100_EMU_IMG': 'an OS image for it', 'CG100_EMU_STORE': 'a storage for it'}
miss = [n for n in NEED if not os.path.isfile(os.environ.get(n, ''))] + ([] if os.path.isfile(G3A) else [G3A])
if miss:
    print('ouremutest: skipped, no ' + ', '.join('%s (%s)' % (m, NEED.get(m, 'the build')) for m in miss))
    print('ouremutest: passed 0 of 0')
    sys.exit(0)

passed = total = 0


def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok:
        print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, info if not ok else ''))


# the OS's first start (its language, its power and battery pages), then Add-ins, CG100+ and past the welcome tour
SETUP = ['tap:' + k for k in 'EXE 1 DOWN EXE DOWN EXE DOWN DOWN EXE DOWN EXE EXE DOWN EXE EXE HOME'.split()]
START = ['watch:TOOLS:12:6', 'k:EXE', 'k:BACK']
# (what it is, the keys): one picture after each, all in one run
APPS = [
    ('HOME', 'HOME'),
    ('Calculate', '1'),
    ('Calculate: 1/3 + 1/4', '1 DIV 3 PLUS 1 DIV 4 EXE'),
    ('Calculate: root 50', 'SQRT 5 0 EXE'),
    ('Calculate: 2 to the 40', '2 POW 4 0 EXE'),
    ('Calculate: sin 30', 'SIN 3 0 EXE'),
    ('Calculate: cos 77, ten digits', 'COS 7 7 EXE'),
    ('Calculate: 9.87 / 0.0123', '9 DOT 8 7 DIV 0 DOT 0 1 2 3 EXE'),
    ('Calculate: division by 0', '5 DIV 0 EXE'),
    ('Equation', 'HOME 2'),
    ('Equation: Polynomial', '2'),
    ('Equation: x squared - 3x + 2', '1 1 EXE MINUS 3 EXE 2 EXE'),
    ('Equation: its roots', 'NEXTTAB'),
    ('Distribution', 'HOME 3'),
    ('Distribution: Normal', '2'),
    ('Distribution: P(X < 1.96)', 'DOWN DOWN DOWN 1 DOT 9 6 EXE NEXTTAB'),
    ('Statistics', 'HOME 4'),
    ('Statistics: three values', '4 EXE 7 EXE 1 2 EXE'),
    ('Graph', 'HOME 5'),
    ('Graph: x squared - 2', 'XTT SQUARE MINUS 2 EXE'),
    ('Graph: drawn', 'NEXTTAB'),
    ('Num Ineq', 'HOME 6'),
    ('Recursion', 'HOME 7'),
    ('Conic Graphs', 'HOME 8'),
    ('3D Graph', 'HOME 9'),
    ('Spreadsheet', 'HOME FRAC'),
    ('Python: its editor', 'HOME POW'),
    ('Python: its shell', 'NEXTTAB'),
    ('Python: 7/2', '7 DIV 2 EXE'),
    ('Python: 2**100', '2 MUL MUL 1 0 0 EXE'),
    ('Base-N', 'HOME SQUARE'),
    ('Financial', 'HOME EXP'),
    ('Geometry', 'HOME COMMA'),
]
DARK = [('Femboy Dark: HOME', 'HOME TAN DOWN DOWN DOWN DOWN EXE DOWN OK UP UP OK HOME')] + \
       [('Femboy Dark: ' + n, k) for n, k in (('Calculate', '1'), ('Equation', 'HOME 2'), ('Distribution', 'HOME 3'),
                                             ('Python', 'HOME POW'), ('Financial', 'HOME EXP'))]
STEPS = APPS + DARK
PHASES = 3

work = tempfile.mkdtemp(prefix='ouremu')        # (Casio's code runs in it: nothing of it is kept)
env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
do = ['put:%s:CGOS.g3a' % os.path.abspath(G3A)] + SETUP + START + [x for _, k in STEPS for x in ['k:' + '+'.join(k.split())] + ['wait:20'] * (PHASES - 1)]
r = subprocess.run([os.environ['CG100_EMU'], '-test.run', '^TestApp$', '-test.timeout', '2h'], capture_output=True, text=True, cwd=work,
                   env=dict(env, IMG=os.environ['CG100_EMU_IMG'], STORE=os.environ['CG100_EMU_STORE'], OUT='', SHOT=os.path.join(work, 's'),
                            DO=';'.join(do)))
log = r.stdout + r.stderr
check('the emulator ran every step, with no fault', r.returncode == 0 and 'bad=0 fault=""' in log, log[-400:])
shots = sorted(glob.glob(os.path.join(work, 's-*.png')), key=lambda f: int(os.path.basename(f).split('-')[1]))[:-1]     # (the last is the end's)
check('a picture for every step', len(shots) >= len(STEPS) * PHASES, len(shots))
shots = shots[-len(STEPS) * PHASES:]


def sim(keys):
    st = tempfile.mkdtemp(dir=work)
    p = subprocess.run([SIM] + keys, capture_output=True, env=dict(env, SIM_APP='os', SIM_FULL='1', SIM_STORE=st), timeout=300)
    return np.asarray(Image.open(io.BytesIO(p.stdout)).convert('RGB')).astype(int) if p.stdout else None


keep = sys.argv[sys.argv.index('--keep') + 1] if '--keep' in sys.argv else None
keys, seen = [], set()


def differ(a, b):
    d = np.abs(a - b).sum(2) > 24                       # (the panel's 5 and 6 bits widened to 8 two ways)
    d[4:9, 5:12] = False                                # the battery's level
    return np.nonzero(d)


for i, (name, k) in enumerate(STEPS):
    keys += k.split()
    pics, b = [np.asarray(Image.open(f).convert('RGB')).astype(int) for f in shots[i * PHASES:(i + 1) * PHASES]], sim(keys)
    if b is None or len(pics) < PHASES or pics[0].shape != b.shape:
        check(name, False, 'no picture, or another size')
        continue
    a = min(pics, key=lambda q: len(differ(q, b)[0]))
    if keep:
        os.makedirs(keep, exist_ok=True)
        Image.fromarray(a.astype(np.uint8)).save(os.path.join(keep, '%02d-calc.png' % i))
        Image.fromarray(b.astype(np.uint8)).save(os.path.join(keep, '%02d-sim.png' % i))
    y, x = differ(a, b)
    check(name, not len(x), '%d pixels differ, from (%d,%d) to (%d,%d)' % (len(x), x.min(), y.min(), x.max(), y.max()) if len(x) else '')
    seen.add(a.tobytes())
check('the steps show %d different screens or more' % (len(STEPS) - 4), len(seen) >= len(STEPS) - 4, len(seen))
shutil.rmtree(work, ignore_errors=True)
print('ouremutest: passed %d of %d' % (passed, total))
