#!/usr/bin/env python3
"""Equation > Simultaneous (Curves): every solution of 2 to 6 equations (cas_any.c, x_eqx.c, equation.c).
    tests/anytest.py [-v]                         COST_SIM=path: another build
1. anytest_cases.txt, "equations | x;y & x;y ...": every real solution, from SymPy's solve() (~: a decimal, from
   mpmath's roots), not from this program. " +": there is no end of them, the ten with x nearest 0. An exact answer
   must come exact, and "there may be more" (" ?") is only said where the list says so.
2. the screens, from what is drawn (SIM_TEXTLOG): no Any row in Simultaneous's list with the + on or off, the Setup's
   six rows, Result in the order of x, the first ten and "More solutions", Degree, FORMAT, every message, AC, HOME and
   back.
Prints 'passed N of M'."""
import scratch
import math, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
SIM = os.environ.get('COST_SIM', '../sim/build/sim')
VERB = '-v' in sys.argv
TMP = tempfile.mkdtemp(prefix='anytest')
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1; passed += bool(ok)
    if not ok or VERB: print('ok  ' if ok else 'FAIL', name, '' if ok else info)

#--- 1. the maths
EXE = TMP + '/any'
CC = ['gcc', '-w', '-O1', '-g', '-fsanitize=address,undefined', '-I../src']
SRC = ['anytest.c'] + ['../src/%s.c' % f for f in ('cas_any', 'cas', 'cas_alg', 'cas_int', 'cas_trig', 'cas_ineq', 'cas_sim', 'cas_series', 'cas_ode', 'cas_tools')]
OBJ = [TMP + '/%s.o' % os.path.basename(f)[:-2] for f in SRC]
with ThreadPoolExecutor(5) as ex: list(ex.map(lambda f, o: subprocess.check_call(CC + ['-c', f, '-o', o]), SRC, OBJ))
subprocess.check_call(CC + ['-o', EXE] + OBJ + ['-lm'])
NAMES = {'sqrt': math.sqrt, 'pi': math.pi, 'E': math.e, 'log': math.log, 'ln': math.log, 'sin': math.sin, 'cos': math.cos}
def num(s): return float(eval(s, {'__builtins__': {}}, NAMES))
def run(lines, **env):
    return subprocess.run([EXE], input='\n'.join(lines) + '\n', capture_output=True, text=True, env=dict(os.environ, **env)).stdout.splitlines()
cases = [l.strip().split(' | ') for l in open('anytest_cases.txt') if l.strip()]
got = run([c for c, _ in cases])
MAYBE = {'x^(3)+Y^(3)=9;x^(2)Y+xY^(2)=6'}       # found by looking outwards, not by a proof: it says so
check('a line for every system', len(got) == len(cases), len(got))
def split(t):
    """(the solutions, the mark at the end)"""
    end = t[-1] if t[-2:] in (' +', ' ?') else ''
    return [p.split(';') for p in t[:len(t) - 2 * bool(end)].split(' & ')], end
def same(a, b): return len(a) == len(b) and all(abs(num(p.lstrip('~')) - num(q)) < 1e-9 for p, q in zip(a, b))
for (c, want), g in zip(cases, got):
    if want.split()[0].isupper(): check(c, g == want, '%s, want %s' % (g, want)); continue
    w, we = split(want); p, pe = split(g)
    ok = not g[0].isupper() and len(w) == len(p) and all(sum(same(a, b) for b in p) == 1 for a in w)
    check(c + ': every solution', ok, '%s, want %s' % (g, want))
    check(c + ': exact', '~' in want or not re.search(r'\d\.\d', g), g)
    check(c + ': its end', pe == ('?' if c in MAYBE else we), g)
first = lambda g: split(g)[0][0]
DEG = ['Y=sin(x);Y=1/2', 'Y=sin(x);x=30', 'Y=tan(x);x=45', 'Y=cos(x);Y^(2)+Y=3/4', 'x=1/2;Y=asin(x)', 'Y=sin(x);x+Z=47;Z=30', 'x=0.3;Y=asin(x)']
g = run(DEG, ANY_DEG='1')
check('Degree', [';'.join(first(q)) for q in g[:5]] == ['30;(1/2)', '30;(1/2)', '45;1', '60;(1/2)', '(1/2);30'], g)
check('Degree: arcs of other values', all(abs(num(q) - w) < 1e-9 for q, w in zip(first(g[6]), (.3, 17.457603123722095))), g[6:])
check('Degree: sin 17 as its value', first(g[5])[0] == '17' and first(g[5])[1].startswith('(0.29237170472273') and first(g[5])[2] == '30' and '&' not in g[5], g[5:])
check('Degree: 30, 150 and on, ten', [q[0] for q in split(g[0])[0]] == ['30', '150', '(-210)', '(-330)', '390', '510', '(-570)', '(-690)', '750', '870'] and g[0].endswith(' +'), g[0])
SLOW = 'sin(x)+Y^(3)+Y=1;x+cos(Y)=2'
for n in (1, 3, 40): check('AC at look %d' % n, run([SLOW], ANY_STOP=str(n)) == ['STOPPED'])
check('AC in the scan', run(['Y=e^(x);Y=ln(x)'], ANY_STOP='900') == ['STOPPED'])

#--- 2. the screens
Y, Z, T, U, V = ('ALPHA ' + k for k in ('MINUS', '0', 'DIV', '1', '2'))
EQ, SQ = 'SHIFT LPAR', 'SQUARE'
def screen(keys, env={}, app='equation'):
    """the words of the last screen drawn, in order"""
    e = dict(os.environ, SIM_APP=app, SIM_TEXTLOG='1', SIM_LOWER='1', SIM_RAD='1')
    e.pop('SIM_VANILLA', None)
    e.update(env)
    e = {k: v for k, v in e.items() if v is not None}
    r = subprocess.run([SIM] + keys.split(), env=e, capture_output=True, timeout=60)
    t = r.stderr.decode('latin1').split('\nKEY ')[-1] if r.returncode == 0 else 'crash %d' % r.returncode
    return [m[2] for m in re.findall(r'^TEXT (-?\d+) (-?\d+) (.*)$', t, re.M)]
def maths(keys, env={}):
    """the maths lines drawn last (the Result's rows)"""
    e = dict(os.environ, SIM_APP='equation', SIM_MATHLOG='1', SIM_TEXTLOG='1', SIM_LOWER='1', SIM_RAD='1')
    e.pop('SIM_VANILLA', None)
    e.update(env)
    e = {k: v for k, v in e.items() if v is not None}
    r = subprocess.run([SIM] + keys.split(), env=e, capture_output=True, timeout=60)
    t = r.stderr.decode('latin1').split('\nKEY ')[-1]
    return [l.split(' ', 3)[-1].replace('\\x90', 'x').replace('\\x87', '-') for l in t.splitlines() if l.startswith('MATH')]
def form(*eqs):
    """to Simultaneous (Curves), the equations typed, then EXE on the empty one: Execute"""
    return ' '.join(['DOWN DOWN DOWN DOWN EXE'] + [e + ' EXE' for e in eqs] + ['EXE'] * (2 <= len(eqs) < 6))
LINE = f'{Y} {EQ} XTT PLUS 1'
CIRCLE = f'XTT {SQ} PLUS {Y} {SQ} {EQ} 2 5'
SIX = [f'XTT PLUS {Y} {EQ} 3', f'{Y} PLUS {Z} {EQ} 5', f'{Z} PLUS {T} {EQ} 7', f'{T} PLUS {U} {EQ} 9', f'{U} PLUS {V} {EQ} 1 1', f'XTT {V} {EQ} 6']
OFF = {'SIM_VANILLA': '1'}
DEGREE = {'SIM_RAD': None}
store = TMP + '/store'
os.mkdir(store)
KEEP = {'SIM_STORE': store}
WAVE = [f'{Y} {EQ} SIN XTT RPAR', f'{Y} {EQ} COS XTT RPAR']
APART = [f'{Y} {EQ} EXP XTT RIGHT', f'{Y} {EQ} SHIFT EXP XTT RPAR']
ROOT2 = [f'XTT {SQ} {EQ} 2', LINE]
J = {
    'top': lambda: screen('OK'), 'last': lambda: screen('OK UP'), 'offlast': lambda: screen('OK UP', OFF),
    'offwrap': lambda: screen('OK UP DOWN', OFF), 'poly': lambda: screen('DOWN OK UP'),
    'setup': lambda: screen(form()), 'to4': lambda: screen(form(CIRCLE, LINE)), 'back': lambda: screen(form() + ' BACK'),
    'two': lambda: maths(form(CIRCLE, LINE) + ' EXE'), 'twot': lambda: screen(form(CIRCLE, LINE) + ' EXE'),
    'three': lambda: maths(form(f'XTT PLUS {Y} PLUS {Z} {EQ} 6', f'XTT {Y} {EQ} 2', f'{Z} {EQ} XTT PLUS {Y}') + ' EXE'),
    'six': lambda: maths(form(*SIX) + ' EXE'), 'sixend': lambda: maths(form(*SIX) + ' EXE' + ' DOWN' * 4),
    'wave': lambda: screen(form(*WAVE) + ' EXE'), 'waveend': lambda: screen(form(*WAVE) + ' EXE' + ' DOWN' * 60),
    'wavedeg': lambda: maths(form(*WAVE) + ' EXE', DEGREE), 'half': lambda: maths(form(f'{Y} {EQ} SIN XTT RPAR', f'{Y} {EQ} 1 DIV 2') + ' EXE', DEGREE),
    'exact': lambda: maths(form(*ROOT2) + ' EXE'), 'dec': lambda: maths(form(*ROOT2) + ' EXE FORMAT'),
    'none': lambda: screen(form(f'XTT PLUS {Y} {EQ} 2', f'XTT PLUS {Y} {EQ} 5') + ' EXE'),
    'inf': lambda: screen(form(f'XTT PLUS {Y} {EQ} 2', f'2 XTT PLUS 2 {Y} {EQ} 4') + ' EXE'),
    'notfound': lambda: screen(form(*APART) + ' EXE'),
    'letter': lambda: screen(form(f'{Y} {EQ} SIN XTT RPAR', f'{Z} PLUS {T} {EQ} 1') + ' EXE'),
    'noteq': lambda: screen(form(f'{Y} {EQ} SIN XTT RPAR', 'XTT PLUS 1') + ' EXE'),
    'missing': lambda: screen(form(LINE) + ' EXE EXE EXE'),
    'stopped': lambda: screen(form(*APART) + ' EXE !AC'), 'afterstop': lambda: screen(form(*APART) + ' EXE !AC BACK'),
    'table': lambda: screen('OK DOWN OK'),
}
with ThreadPoolExecutor(4) as ex: R = {k: f.result() for k, f in {k: ex.submit(v) for k, v in J.items()}.items()}
has = lambda k, *w: all(any(x in t for t in R[k]) for x in w)
def shows(name, k, *w): check(name, has(k, *w), R[k])
for k, n in (('top', 'the list'), ('last', 'its end'), ('offlast', 'its end, + off'), ('offwrap', 'its start, + off'), ('poly', 'Polynomial')):
    check(n + ': no Any row', 'Any' not in R[k] and R[k], R[k])
check('the list is Casio\'s', [t for t in R['top'] if t in '23456'] == ['2', '3', '4', '5'] and '6' in R['last'], R['top'])
shows('the Setup', 'setup', 'Eq1', 'Eq2', 'Eq3', 'Eq4', 'Eq5', 'Eq6')
check('EXE on an empty equation: Execute, all six passed', has('to4', 'Eq6') and not has('to4', 'Eq1'), R['to4'])
shows('BACK: Type', 'back', 'Simultaneous (Curves)')
check('circle and line: both, smallest x first', R['two'] == ['x=-4', 'y=-3', 'x=3', 'y=4'], R['two'])
shows('... each with its name', 'twot', 'Solution 1', 'Solution 2')
check('... and no more than that', not has('twot', 'ore solutions'), R['twot'])
check('three letters, both', R['three'][:4] == ['x=1', 'y=2', 'z=3', 'x=2'], R['three'])
check('six letters', R['six'][:5] == ['x=1', 'y=2', 'z=3', 't=4', 'u=5'] and 'v=6' in R['sixend'], R['six'] + R['sixend'])
shows('sin x=cos x', 'wave', 'Solution 1', 'Solution 2')
shows('... ten, then "More solutions"', 'waveend', 'Solution 10', 'More solutions')
check('... no eleventh', not has('waveend', 'Solution 11'), R['waveend'])
check('... in Degree 45 first', R['wavedeg'][0] == 'x=45', R['wavedeg'])
check('sin x=1/2 in Degree: 30, then 150', R['half'][0] == 'x=30' and 'x=150' in R['half'], R['half'])
check('exact', len(R['exact']) == 4 and '1.4142' not in ''.join(R['exact']), R['exact'])
check('FORMAT: decimals', len(R['dec']) == 4 and R['dec'][0].startswith('x=-1.41421356') and R['dec'][3].startswith('y=2.41421356') and R['dec'][1].startswith('y=-0.41421356'), R['dec'])
shows('No Solution, and why', 'none', 'Left with 0 = a non-zero number')
shows('Infinitely Many Solutions, and why', 'inf', 'An equation cancels to 0 = 0')
shows('Not Found', 'notfound', 'Not Found', 'No point found that fits all')
shows('more letters than equations', 'letter', 'Syntax ERROR', 'More letters than equations', 'type another equation')
shows('not an equation', 'noteq', 'Type an equation, with =')
shows('an empty row', 'missing', 'Missing Value', 'Fill in Eq2')
shows('AC stops', 'stopped', 'Stopped (AC)')
check('... and back at the Setup', any(t.startswith('Eq6') for t in R['afterstop']) and 'Stopped (AC)' not in R['afterstop'], R['afterstop'])
check('3 Unknowns is Casio\'s table still', 'Z=' in R['table'] and 'Execute' not in R['table'], R['table'])
print('passed %d of %d' % (passed, total))
