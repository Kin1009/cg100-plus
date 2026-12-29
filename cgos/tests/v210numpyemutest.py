#!/usr/bin/env python3
"""V210NUMPY: numpy on the emulated calculator (OS 02.20, the real CGOS.g3a and its parts; v200animemu.py's driver).

1. cases  every line of v210numpy/cases.txt gives the text there that the same code gives on a PC (which v210numpytest.py compares with the
          real numpy): the compiler, the C library and the byte order are other ones
2. speed  import, a 50 by 50 system, 10,000 sines, a graph of 1000 points: within their time (45 million instructions a second, no caches)
3. stop   AC ends what runs long inside one call of numpy within a second
4. numworks  the screen and the keys of its scripts (kandinsky, ion): how fast, and AC
5. big    100,000 decimals fit, too many are a MemoryError, and the script goes on
    v210numpyemutest.py [-v] [part ...]
Prints 'v210numpyemu: passed/total'."""
import glob, os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
os.environ.setdefault('CG_V200ANIM_WORK', os.path.join(HERE, 'out', 'v210numpyemu'))
from concurrent.futures import ThreadPoolExecutor
import v200animemu as A
V = '-v' in sys.argv
PARTS = [a for a in sys.argv[1:] if a[0] != '-'] or ['cases', 'speed', 'numworks', 'stop', 'big']
passed = total = 0
def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok: print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, '' if ok and not V else str(why)[:400]), flush=True)
if A.missing(): sys.exit('needs: %s' % A.missing())
A.build()
SW, OK = '%x' % A.sym('mpy_switch'), 'peek=%x:1' % A.sym('mpy_ok')
def run(name, text, files=(), wait=20000, more=()):
    """(ms from the first switch to the script's stack to the last back, did it end without an error, the driver's log)"""
    f = os.path.join(A.WORK, 'n_%s.py' % name)
    if not os.path.exists(f) or open(f).read() != text: open(f, 'w').write(text)
    o = A.drv('load=' + A.installed('n_' + name, {}, files=((f, 'module.py'),) + tuple(files)), 'press=POW', 'wait=2500', 'slice=1', 'bpt=%s:100000' % SW, 't0', 'press=NEXTTAB', 'wait=%d' % wait, *more, OK)
    t = [float(x) for x in re.findall(r'^BP %s ([\d.]+)' % SW, o, re.M)]
    return t[-1] - t[0] if len(t) > 1 else -1, 'FAULT' not in o and re.findall(r'^peek \w+ (\w\w)', o, re.M)[-1:] == ['01'], o
CALC = '''import numpy as np
bad = n = 0
for b in open('want.txt').read().split('>>> ')[1:]:
    line, want = b.split('\\n', 1)
    k = line.rfind('; ')
    g = {'np': np}
    try:
        if k > 0: exec(line[:k], g)
        r = str(eval(line[k + 2 if k > 0 else 0:], g))
    except Exception as e:
        r = type(e).__name__ + ': ' + str(e)
    n += 1
    if r.rstrip() != want.rstrip():
        bad += 1
        print(line[:80]); print('PC', want[:70].rstrip()); print('here', r[:70])
print(n, bad)
if bad or n != %d: 1/0
'''
SPEED = {       # name: (script, ms at most)
    'import': ('import numpy as np\n', 300),
    'a system of 50': ('import numpy as np\nA=np.random.rand(50,50)+5*np.eye(50)\nb=np.random.rand(50)\nx=np.linalg.solve(A,b)\nif abs(A@x-b).max()>1e-10: 1/0\n', 1200),
    'the inverse of 50 by 50': ('import numpy as np\nA=np.random.rand(50,50)+5*np.eye(50)\nif abs(A@np.linalg.inv(A)-np.eye(50)).max()>1e-10: 1/0\n', 5000),
    '10,000 sines': ('import numpy as np\nx=np.linspace(0,10,10000)\ny=np.sin(x)*x+1\nif abs(y.mean()-1.78)>0.02: 1/0\n', 2500),
    'a plot of 1000 points': ('import numpy as np\nimport matplotlib.pyplot as plt\nx=np.linspace(0,10,1000)\nplt.plot(x,np.sin(x))\nplt.show()\n', 5000),
}
STOP = {
    'a product': 'A=np.ones((250,250))\nwhile 1: A@A',
    'an inverse': 'A=np.random.rand(150,150)+5*np.eye(150)\nnp.linalg.inv(A)\nnp.linalg.inv(A)',
    'sines': 'x=np.arange(60000.0)\nwhile 1: np.sin(x)',
    'sorting': 'x=np.random.rand(9000)\nwhile 1: np.sort(x)',
    'text': 'x=np.random.rand(30,30)\nwhile 1: str(x)',
}
POOL = ThreadPoolExecutor(int(os.environ.get('CG_EMU_JOBS', '4')))
if 'cases' in PARTS:
    with tempfile.TemporaryDirectory() as t:
        O = '../sim/build/'
        r = subprocess.run(['gcc', '-w', '-O1', '-DM2_HOST', '-DNDEBUG', '-I../mpy129', '-o', t + '/h', 'pyharness129.c'] + glob.glob(O + 'objpy129/*.o') + [O + 'objpy/formatfloat.o', '../src/inflate.c', '-lm'], capture_output=True, text=True)
        if r.returncode: sys.exit(r.stderr[:1000])
        want = subprocess.run([t + '/h', 'v210numpy', 'import run'], capture_output=True).stdout.decode('latin1')
    blocks = ('\n' + want).split('\n>>> ')[1:]
    # (what is another number each time can't be compared by its text)
    blocks = [b for b in blocks if 'random.rand' not in b or 'shape' in b or 'Error' in b]
    N = 8
    def some(i):
        b = blocks[len(blocks) * i // N:len(blocks) * (i + 1) // N]
        f = os.path.join(A.WORK, 'want%d.txt' % i)
        open(f, 'w').write(''.join('>>> %s\n' % x for x in b))
        return run('case%d' % i, CALC % len(b), files=((f, 'want.txt'),), wait=60000, more=('shot=%s/case%d.png' % (A.WORK, i),))
    check('cases: all of them', len(blocks) > 600, len(blocks))
    for i, (ms, ok, o) in enumerate(POOL.map(some, range(N))): check('cases: part %d of %d as on the PC' % (i + 1, N), ok and ms > 0, '%d ms, see out/v210numpyemu/case%d.png' % (ms, i))
if 'speed' in PARTS:
    for (n, (_, most)), (ms, ok, o) in zip(SPEED.items(), POOL.map(lambda a: run('speed_' + re.sub(r'\W', '_', a[0]), a[1][0]), SPEED.items())):
        check('speed: %s: right, and in %d ms' % (n, most), ok and 0 < ms <= most, '%d ms, ok %s' % (ms, ok))
if 'numworks' in PARTS:
    # NumWorks' screen: 100 moves of a square over it, as a game makes them; a key held is seen, let go it isn't; AC in its loop
    ms, ok, o = run('nw_pace', 'from kandinsky import *\nfill_rect(0,0,320,222,"b")\nfor i in range(100):\n  fill_rect(i,99,30,30,"b")\n  fill_rect(i+1,99,30,30,"r")\n  draw_string(str(i),0,0)\nif get_pixel(110,110)!=(248,0,0): 1/0\n')
    check('numworks: 100 moves of a game in 2500 ms', ok and 0 < ms <= 2500, '%d ms, ok %s' % (ms, ok))
    ms, ok, o = run('nw_keys', 'from ion import *\nwhile not keydown(KEY_RIGHT): pass\nwhile keydown(KEY_RIGHT): pass\nif keydown(KEY_LEFT): 1/0\n', wait=1500, more=('down=RIGHT', 'wait=300', 'up=RIGHT', 'wait=800'))
    check('numworks: a key is down as long as it is held', ok and 1600 < ms < 2000, '%d ms, ok %s' % (ms, ok))
    ms, ok, o = run('nw_ac', 'from kandinsky import *\nfrom ion import *\nwhile 1:\n  if keydown(KEY_OK): fill_rect(0,0,9,9,"r")\n', wait=1500, more=('down=AC', 'wait=100', 'up=AC', 'wait=1500'))
    check('numworks: AC stops a loop that looks at keys', not ok and 'FAULT' not in o and 1300 < ms < 2200, '%d ms, ok %s' % (ms, ok))
if 'stop' in PARTS:
    HOLD = 2500
    for n, (ms, ok, o) in zip(STOP, POOL.map(lambda a: run('stop_' + re.sub(r'\W', '_', a[0]), 'import numpy as np\n' + a[1] + '\n', wait=HOLD, more=('down=AC', 'wait=100', 'up=AC', 'wait=2500', 'shot=%s/stop_%s.png' % (A.WORK, re.sub(r'\W', '_', a[0])))), STOP.items())):
        check('stop: %s' % n, not ok and 'FAULT' not in o and HOLD - 300 < ms < HOLD + 1000, 'over %d ms after the start, AC at %d' % (ms, HOLD))
if 'big' in PARTS:
    ms, ok, o = run('big', 'import numpy as np\na=np.zeros(100000)\na+=1\nif a.sum()!=100000: 1/0\nn=0\nfor i in range(3):\n  try: b=np.zeros(10**6)\n  except MemoryError: n+=1\nif n!=3: 1/0\n')
    check('big: 100,000 decimals, and a MemoryError that can be caught', ok, o[-300:])
    ms, ok, o = run('again', 'import numpy as np\nfor i in range(60): b=np.zeros(20000)+i\nif b[7]!=59: 1/0\n')
    check('big: what is no longer used is there again', ok, o[-300:])
print('v210numpyemutest: passed %d of %d' % (passed, total))
