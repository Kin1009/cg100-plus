#!/usr/bin/env python3
"""V210SOLVEWHOLE (Sayer, 29 Dec, two photos): Equation > Solver on 40C18 = 40!/(18! p!) said "Can't Solve!", and its lit row was struck through in a
dark theme.

n!, nCr and nPr are there for whole numbers only: the Solver tries whole numbers from the value it starts at. n! takes a whole number that is worked
out, not only one that is typed. The row of a wide fraction's bar is the lit row's from side to side.
    python3 tests/v210solvewholetest.py [-v]          Prints 'passed N of M'."""
import math, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
SIM = os.environ.get('SIM', '../sim/build/sim')
V = '-v' in sys.argv
jobs = []


def run(keys, **e):
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    env.update(SIM_APP='equation', SIM_FULL='1', SIM_TEXTLOG='1', **{k: str(v) for k, v in e.items()})
    r = subprocess.run([SIM] + keys.split(), env=env, capture_output=True, timeout=120)
    log = r.stderr.decode('latin-1')
    w, h = map(int, r.stdout.split(b'\n', 2)[1].split())
    return re.findall(r'^TEXT -?\d+ -?\d+ (.*)$', log[log.rfind('KEY '):], re.M), (w, h, r.stdout[-3 * w * h:])


def digits(n): return ' '.join('MINUS' if c == '-' else c for c in str(n))
D, X, EQ = 'DOWN DOWN OK ', ' EXE DOWN DOWN DOWN DOWN EXE', ' SHIFT LPAR '
F, C, P = ' CATALOG 3 1 ', ' CATALOG 3 3 ', ' CATALOG 3 2 '
SAYER = '4 0' + C + '1 8' + EQ + 'FRAC 4 0' + F + 'DOWN LPAR 1 8' + F + 'RPAR MUL LPAR XTT' + F + 'RPAR'


def root(name, eq, want, **e):
    """want: the root, or None: Can't Solve!"""
    def go():
        t, _ = run(D + eq + X, **e)
        if want is None: return any("Can't Solve" in x for x in t), t
        return any(x.strip() in ('=' + str(want), str(want)) for x in t) and any('Lft' in x for x in t) and 'Continue' not in t, t
    jobs.append((name, go))


root('40C18=40!/(18! x!)', SAYER, 22)
root('... started at 20.4', SAYER, 22, SIM_X=20.4)
root('... started at 60', SAYER, 22, SIM_X=60)
for n in (3, 5, 10, 20, 69): root('x!=%d!' % n, 'XTT' + F + EQ + digits(n) + F, n)
root('x!=7: none', 'XTT' + F + EQ + '7', None)
root('(x+2)!=720', 'LPAR XTT PLUS 2 RPAR' + F + EQ + '7 2 0', 4)
for n in (3, 100, 999, 1003, 5000, 77777): root('xC2, x=%d' % n, 'XTT' + C + '2' + EQ + digits(math.comb(n, 2)), n)
root('xC2=4951: none', 'XTT' + C + '2' + EQ + '4 9 5 1', None)
root('xC2=12497501: none', 'XTT' + C + '2' + EQ + digits(12497501), None)
root('xP3=720', 'XTT' + P + '3' + EQ + '7 2 0', 10)
root('40C18=40Cx, from 0: the first', '4 0' + C + '1 8' + EQ + '4 0' + C + 'XTT', 18)
root('... from 30: the other', '4 0' + C + '1 8' + EQ + '4 0' + C + 'XTT', 22, SIM_X=30)
# what was solved before is solved the same way
root('x^2=9', 'XTT SQUARE' + EQ + '9', 3, SIM_X=2)
root('x^3=27', 'XTT POW 3 RIGHT' + EQ + '2 7', 3, SIM_X=2)


def lit():
    out = []
    for th in ('Dark', 'Midnight', 'Femboy Dark', 'Sunset', 'High Contrast Dark'):
        _, (w, h, px) = run(D + SAYER + ' EXE UP UP UP UP UP UP UP', SIM_THEME=th)
        at = lambda x, y: px[3 * (y * w + x):3 * (y * w + x) + 3]
        sel = at(385, 52)                       # the lit row's colour, near its right end
        out += ['%s row %d' % (th, y) for y in range(50, 98) if at(385, y) != sel or at(380, y) != sel]
        if sel == at(385, 110): out.append(th + ': not lit')
    return not out, out


jobs.append(('the lit equation is one colour from top to bottom, no line through it', lit))
passed = 0
with ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as ex:
    for (name, _), (ok, why) in zip(jobs, ex.map(lambda j: j[1](), jobs)):
        passed += bool(ok)
        if V or not ok: print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, '' if ok else str(why)[:500]))
print('v210solvewholetest: passed %d of %d' % (passed, len(jobs)))
