#!/usr/bin/env python3
"""V210CAS: CAS pages (src/cw_*.c, CGCAS.CGP; docs/documents.md), through sim-giac: the host's giac in place of the calculator's.

  1. sums    over 200 questions from every menu. What is right is written here or worked out by SymPy and mpmath, never taken from the program:
             values and formulas are compared in numbers at random places, an antiderivative is differentiated, the solutions of a differential
             equation are put into it, a matrix's parts are multiplied together again, sets of roots have to be complete.
  2. no      what has no answer says so: divergent, undefined, no limit. A wrong answer is the worst outcome
  3. same    an answer doesn't hang on what was asked before (giac keeps what it assumed on the way)
  4. alone   without giac: right answers or "needs giac", never another one
  5. menus   every row and every example types something that can be read, goes through a document's text unchanged, and is answered
  6. page    letters, functions, assumptions, matrices of a page; what names a letter stays one; CATALOG, SHIFT CATALOG, FORMAT, Working, HOME's icon
    python3 tests/v210castest.py [-v] [words of a check]"""
import itertools, os, random, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
SIM, SIMG = '../sim/build/sim', '../sim/build/sim-giac'
VERB = '-v' in sys.argv
passed = total = 0


def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, str(info)[:400] if not ok or VERB else ''))


if not os.path.exists(SIMG):
    print('v210castest: no %s (cgos/sim/build.sh with SIM_GIAC and libgiac-dev)' % SIMG)
    print('passed 0 of 1')
    sys.exit(1)
sys.path.append(os.path.expanduser('~/dev/cg100/venv/lib/python3.12/site-packages'))     # (SymPy, where the system's Python has none)
import mpmath as mp
import scratch
from sciplay import LET
import sympy as sp

TMP = tempfile.mkdtemp()
COUNT = itertools.count()
ENV = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
SPECIAL = {'<=': '\x10', '>=': '\x12', '!=': '\x11', 'pi': '\xe6O', 'inf': '\x7fS'}


def chunk(lines, sim, env, i):
    f = os.path.join(TMP, 'lines%s' % i)
    text = '\n'.join(lines) + '\n'
    for a_, b_ in SPECIAL.items(): text = text.replace(a_, b_)
    open(f, 'w', encoding='latin-1').write(text)
    p_ = subprocess.run([sim, '--cw', f], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, timeout=1500, env=dict(ENV, **env))
    r_ = [l.split('\t') for l in p_.stdout.decode('latin-1').replace('\x90', 'x').split('\n') if l.count('\t') == 4]
    if len(r_) != len(lines): check('stopped at: ' + lines[len(r_)] if len(r_) < len(lines) else 'more results than lines', False, 'exit %d' % p_.returncode)
    return [l[1:] for l in r_] + [['CRASH', '', '', '']] * (len(lines) - len(r_))


def batch(lines, sim=SIMG, **env):
    """[(OK, SYNTAX ..., giac's text or why, note, as shown)] for lines as a menu types them; 40 to a run, a few runs at once"""
    n_ = next(COUNT)
    with ThreadPoolExecutor(6) as pool:
        return sum(pool.map(lambda i: chunk(lines[i:i + 40], sim, env, '%d.%d' % (n_, i)), range(0, len(lines), 40)), [])


# --- giac's text as SymPy's ---------------------------------------------------------------------------------------------------------------------------------
a, b, c, d, k, n, m, r, s, t, u, w, x, y, z, p, q = sp.symbols('a b c d k n m r s t u w x y z p q')
C = sp.symbols('c0:10')
N = sp.symbols('n0:10')
pi, E, I, oo = sp.pi, sp.E, sp.I, sp.oo
NAMES = {**{chr(97 + i): sp.Symbol(chr(97 + i)) for i in range(26)}, 'vvxx': x, 'vvrr': sp.Symbol('r'), 'vvtt': sp.Symbol('theta'),
         **{'vvq%d' % i: C[i] for i in range(10)}, **{'vvm%d' % i: N[i] for i in range(10)},
         **{'vv' + chr(97 + i): sp.Symbol(chr(97 + i)) for i in range(26)},
         'pi': pi, 'i': I, 'inf': oo, 'exp': sp.exp, 'ln': sp.log, 'log10': lambda v: sp.log(v, 10), 'abs': sp.Abs, 'sqrt': sp.sqrt, 'sin': sp.sin, 'cos': sp.cos, 'tan': sp.tan,
         'asin': sp.asin, 'acos': sp.acos, 'atan': sp.atan, 'sinh': sp.sinh, 'cosh': sp.cosh, 'tanh': sp.tanh, 'asinh': sp.asinh, 'acosh': sp.acosh, 'atanh': sp.atanh,
         'sec': sp.sec, 'csc': sp.csc, 'cot': sp.cot, 'Heaviside': lambda v: sp.Heaviside(v), 'erf': sp.erf, 'LambertW': sp.LambertW, 'Gamma': sp.gamma, 'factorial': sp.factorial,
         'Si': sp.Si, 'Ci': sp.Ci, 'Ei': sp.Ei, 'root': lambda i_, v: sp.real_root(v, i_), 'comb': sp.binomial, 'floor': sp.floor, 're': sp.re, 'im': sp.im, 'conj': sp.conjugate, 'arg': sp.arg}


def tree(text):
    """the answer as SymPy has it; lists are lists, a = b a tuple ('=', a, b)"""
    text = text.replace('^', '**')
    text = re.sub(r'(?<![\w.])(\d+)(?![\w.])', r'Integer(\1)', text)
    return eval(text.replace('=', '==') if '=' in text and not re.search('[<>!]', text) else text, {'__builtins__': {}, 'Integer': sp.Integer}, NAMES)


def num(e, at): return complex(sp.N(sp.sympify(e).subs(at), 25))


def places(e, count=6, lo=.3, hi=2.7, seed=5):
    g = random.Random(seed)
    free = sorted(set().union(*[sp.sympify(v).free_symbols for v in e]), key=str)
    for _ in range(count): yield {v: sp.Float(g.uniform(lo, hi), 25) for v in free}


def near(v, q_, tol=1e-7): return abs(v - q_) <= tol * (1 + max(abs(v), abs(q_)))


def equal(e, f, **kw):
    e, f = sp.sympify(e), sp.sympify(f)
    if e in (oo, -oo) or f in (oo, -oo): return e == f
    seen = 0
    for at in places([e, f], **kw):
        try: v, g = num(e, at), num(f, at)
        except (TypeError, ValueError, ZeroDivisionError): continue
        if v != v or g != g: continue
        if not near(v, g): return False
        seen += 1
    return seen > 0


def flat(v): return [i for j in v for i in flat(j)] if isinstance(v, (list, tuple)) else [v]


# --- 1. the sums --------------------------------------------------------------------------------------------------------------------------------------------
# (line, how it is looked at, what is right)
V, F, S, IN, DE, MAT, NO, W = 'value', 'slope', 'set', 'where', 'ode', 'matrix', 'no', 'words'
half = sp.Rational(1, 2)
g3 = sp.sqrt(3)
SUMS = {'Algebra': [
    ('simplify((x^2-1)/(x-1))', V, x + 1), ('simplify(sin(x)^2+cos(x)^2)', V, 1), ('simplify(sqrt(x^2))', V, sp.Abs(x)), ('simplify(sqrt(8)+sqrt(2))', V, 3 * sp.sqrt(2)),
    ('simplify(sqrt(3+2sqrt(2)))', V, 1 + sp.sqrt(2)), ('simplify((a^3-b^3)/(a-b))', V, a**2 + a * b + b**2), ('simplify(sin(2x)/sin(x))', V, 2 * sp.cos(x)),
    ('simplify(exp(2ln(x)))', V, x**2), ('simplify(1/(1/x+1/y))', V, x * y / (x + y)), ('simplify((1+i)^8)', V, 16), ('simplify(tan(x)cos(x))', V, sp.sin(x)),
    ('expand((a+b)^4)', V, sp.expand((a + b)**4)), ('expand((x-1)(x+2)(x-3))', V, x**3 - 2 * x**2 - 5 * x + 6), ('expand((x+y+z)^2)', V, sp.expand((x + y + z)**2)),
    ('factor(x^2-5x+6)', V, (x - 2) * (x - 3)), ('factor(x^4-1)', V, x**4 - 1), ('factor(x^3+y^3)', V, x**3 + y**3), ('factor(ax+ay+bx+by)', V, (a + b) * (x + y)),
    ('factor(360)', V, 360), ('factor(x^2-2)', V, x**2 - 2), ('cfactor(x^2+1)', V, x**2 + 1), ('cfactor(x^2+4x+13)', V, x**2 + 4 * x + 13),
    ('partfrac((3x+5)/((x-1)(x+3)))', V, (3 * x + 5) / ((x - 1) * (x + 3))), ('partfrac(1/(x^3-x))', V, 1 / (x**3 - x)), ('partfrac(x^3/(x^2-1))', V, x**3 / (x**2 - 1)),
    ('partfrac((x^2+1)/(x(x-1)^2))', V, (x**2 + 1) / (x * (x - 1)**2)), ('partfrac(1/(x^4-1))', V, 1 / (x**4 - 1)), ('cpartfrac(1/(x^2+1))', V, 1 / (x**2 + 1)),
    ('subst(x^2+3x,x=2)', V, 10), ('subst(x^2+y,x=y+1)', V, (y + 1)**2 + y), ('collect(x^2+ax+3x+b,x)', V, x**2 + (a + 3) * x + b),
    ('polydiv(x^3+1,x-1)', V, (x**3 + 1) / (x - 1)), ('quo(x^3+1,x-1)', V, x**2 + x + 1), ('rem(x^3+1,x+2)', V, -7), ('compsq(x^2+6x+1)', V, (x + 3)**2 - 8),
    ('discriminant(ax^2+bx+c,x)', V, b**2 - 4 * a * c), ('trig2exp(cos(x))', V, sp.cos(x)), ('(-8)^(1/3)', V, -2), ('x+x', V, 2 * x), ('1/3+1/6', V, half)],
  'Solve': [
    ('solve(x^2-5x+6=0,x)', S, [2, 3]), ('solve(ax^2+bx+c=0,x)', S, [(-b + sp.sqrt(b**2 - 4 * a * c)) / 2 / a, (-b - sp.sqrt(b**2 - 4 * a * c)) / 2 / a]),
    ('solve(x^2=a,x)', S, [sp.sqrt(a), -sp.sqrt(a)]), ('solve(s=ut+at^2/2,a)', S, [2 * (s - u * t) / t**2]), ('solve(a/x+b=c,x)', S, [a / (c - b)]),
    ('solve(y=(ax+b)/(cx+d),x)', S, [(b - d * y) / (c * y - a)]), ('solve(exp(ax)=b,x)', S, [sp.log(b) / a]), ('solve(ax^2=b,x)', S, [sp.sqrt(b / a), -sp.sqrt(b / a)]),
    ('solve(sqrt(x+1)=x-1,x)', S, [3]), ('solve(sqrt(2x+3)-sqrt(x+1)=1,x)', S, [-1, 3]), ('solve(sqrt(x+1)=x+1,x)', S, [-1, 0]), ('solve(abs(x-2)=3,x)', S, [-1, 5]),
    ('solve(abs(x)=abs(x-4),x)', S, [2]), ('solve(2^x=8,x)', S, [3]), ('solve(3^x=5,x)', S, [sp.log(5) / sp.log(3)]), ('solve(exp(2x)-3exp(x)+2=0,x)', S, [0, sp.log(2)]),
    ('solve(ln(x)+ln(x-1)=ln(2),x)', S, [2]), ('solve(ln(x)=-1,x)', S, [1 / E]), ('solve(log10(x)=2,x)', S, [100]), ('solve(root(3,x)=-2,x)', S, [-8]),
    ('solve(x^3-6x^2+11x-6=0,x)', S, [1, 2, 3]), ('solve(x^3-3x+1=0,x)', S, sp.Poly(x**3 - 3 * x + 1).nroots(30)), ('solve(x^4-10x^2+1=0,x)', S, [i * sp.sqrt(2) + j * g3 for i in (1, -1) for j in (1, -1)]),
    ('solve((x-1)^2(x+3)(x^2-2)=0,x)', S, [1, -3, sp.sqrt(2), -sp.sqrt(2)]), ('solve(x^2-1000x+1=0,x)', S, [500 - sp.sqrt(249999), 500 + sp.sqrt(249999)]),
    ('solve(x^5-x-1=0,x)', S, [sp.nsolve(x**5 - x - 1, 1.1, prec=30)]), ('solve(exp(x)=x+2,x)', S, [sp.nsolve(sp.exp(x) - x - 2, 1, prec=30), sp.nsolve(sp.exp(x) - x - 2, -2, prec=30)]),
    ('solve(x/(x-1)=1/(x-1),x)', W, 'No solution'), ('solve(sqrt(x)=-1,x)', W, 'No solution'), ('solve(sin(x)=2,x)', W, 'No '), ('solve(x^2+1=0,x)', W, 'No '), ('solve(x=x,x)', W, 'True for every x'),
    ('solve(sin(x)=1/2,x)', 'turns', sp.sin(x) - half), ('solve(cos(2x)=0,x)', 'turns', sp.cos(2 * x)), ('solve(tan(x)=1,x)', 'turns', sp.sin(x) - sp.cos(x)),
    ('solve(2sin(x)^2+3cos(x)=3,x)', 'turns', 2 * sp.sin(x)**2 + 3 * sp.cos(x) - 3), ('solve(sin(2x)=sin(x),x)', 'turns', sp.sin(2 * x) - sp.sin(x)), ('solve(tan(x)=2,x)', 'turns', sp.sin(x) - 2 * sp.cos(x)),
    ('solve([x+y=3,x-y=1],[x,y])', S, [[2, 1]]), ('solve([x^2+y^2=5,xy=2],[x,y])', S, [[1, 2], [2, 1], [-1, -2], [-2, -1]]), ('solve([ax+y=1,x-y=2],[x,y])', S, [[3 / (a + 1), (1 - 2 * a) / (a + 1)]]),
    ('solve([x+y+z=6,x-y=1,x+z=4],[x,y,z])', S, [[3, 2, 1]]), ('solve([x+y=1,x+y=2],[x,y])', W, 'No solution'),
    ('csolve(x^3=8,x)', S, [2, -1 + I * g3, -1 - I * g3]), ('csolve(x^2+2x+5=0,x)', S, [-1 + 2 * I, -1 - 2 * I]), ('csolve(x^4+1=0,x)', S, [(i + j * I) / sp.sqrt(2) for i in (1, -1) for j in (1, -1)]),
    ('solve(x^2>4,x)', IN, lambda v: v * v > 4), ('solve(x^2<4,x)', IN, lambda v: v * v < 4), ('solve((x-1)/(x+2)>=0,x)', IN, lambda v: v != -2 and (v - 1) / (v + 2) >= 0),
    ('solve(1/x>1,x)', IN, lambda v: v != 0 and 1 / v > 1), ('solve(abs(x-1)<2,x)', IN, lambda v: abs(v - 1) < 2), ('solve(sqrt(x)<2,x)', IN, lambda v: 0 <= v < 4),
    ('solve(x^3>x,x)', IN, lambda v: v**3 > v), ('solve(exp(x)>2,x)', IN, lambda v: mp.exp(v) > 2), ('solve(ln(x)<1,x)', IN, lambda v: 0 < v < mp.e), ('solve((x+1)/(x-1)<2,x)', IN, lambda v: v != 1 and (v + 1) / (v - 1) < 2),
    ('solve(x^2+x-1<=0,x)', IN, lambda v: v * v + v - 1 <= 0), ('solve(x^2<=0,x)', IN, lambda v: v == 0)],
  'Calculus': [
    ('diff(x^3sin(x),x)', V, 3 * x**2 * sp.sin(x) + x**3 * sp.cos(x)), ('diff(x^x,x)', V, x**x * (sp.log(x) + 1)), ('diff(ln(sin(x)),x)', V, sp.cot(x)), ('diff(x^2y^3,x,y)', V, 6 * x * y**2),
    ('diff(exp(ax),x)', V, a * sp.exp(a * x)), ('diff(atan(x),x)', V, 1 / (1 + x**2)), ('diff(abs(x),x)', V, sp.Integer(1)), ('diff(sin(t)/t,t)', V, sp.cos(t) / t - sp.sin(t) / t**2),
    ('grad(x^2y,[x,y])', V, [2 * x * y, x**2]), ('divergence([x^2,xy],[x,y])', V, 3 * x), ('curl([y,-x,0],[x,y,z])', V, [0, 0, -2]), ('laplacian(ln(x^2+y^2),[x,y])', V, 0), ('hessian(x^2y,[x,y])', V, [[2 * y, 2 * x], [2 * x, 0]]),
    *[('integrate(%s,x)' % e, F, f) for e, f in (('x^2exp(x)', x**2 * sp.exp(x)), ('1/x', 1 / x), ('x^n', x**n), ('ln(x)', sp.log(x)), ('sec(x)', 1 / sp.cos(x)), ('tan(x)', sp.tan(x)), ('exp(x)sin(x)', sp.exp(x) * sp.sin(x)),
        ('1/(1+x^2)', 1 / (1 + x**2)), ('1/(x^2-1)', 1 / (x**2 - 1)), ('1/(1+x^4)', 1 / (1 + x**4)), ('1/sqrt(1-x^2)', None), ('sqrt(1+x^2)', sp.sqrt(1 + x**2)), ('sin(x)^3', sp.sin(x)**3), ('cos(ax)', sp.cos(a * x)),
        ('1/(x^2+a^2)', 1 / (x**2 + a**2)), ('exp(-x^2)', sp.exp(-x**2)), ('x/(ax+b)', x / (a * x + b)), ('sin(x)/x', sp.sin(x) / x), ('1/(2+cos(x))', 1 / (2 + sp.cos(x))), ('atan(x)', sp.atan(x)), ('x^3/(x^2+1)', x**3 / (x**2 + 1)))],
    ('integrate(x^2,x,0,a)', V, a**3 / 3), ('integrate(1/sqrt(x),x,0,1)', V, 2), ('integrate(ln(x),x,0,1)', V, -1), ('integrate(sqrt(1-x^2),x,0,1)', V, pi / 4), ('integrate(sin(x)^2,x,0,pi)', V, pi / 2),
    ('integrate(abs(x),x,-1,2)', V, sp.Rational(5, 2)), ('integrate(sqrt(x^2),x,-1,1)', V, 1), ('integrate(exp(-x^2),x,-inf,inf)', V, sp.sqrt(pi)), ('integrate(sin(x)/x,x,0,inf)', V, pi / 2), ('integrate(1/x^2,x,1,inf)', V, 1),
    ('integrate(1/(1+x^2),x,-inf,inf)', V, pi), ('integrate(1/(2+cos(x)),x,0,2pi)', V, 2 * pi / g3), ('integrate(sqrt(1+cos(x)),x,0,2pi)', V, 4 * sp.sqrt(2)), ('integrate(x^2exp(-x^2),x,-inf,inf)', V, sp.sqrt(pi) / 2),
    ('integrate(1/sqrt(1-x^2),x,-1,1)', V, pi), ('integrate(1/(x*ln(x)^2),x,2,inf)', V, 1 / sp.log(2)), ('integrate(cos(ax),x,0,1)', V, sp.sin(a) / a), ('integrate(x^x,x,0,1)', V, 0.78343051071213440705926438652697546940768199),
    ('integrate(ln(x)/(1+x^2),x,0,inf)', V, 0), ('integrate(sin(x)^2/x^2,x,-inf,inf)', V, pi), ('integrate(exp(-x)x^3,x,0,inf)', V, 6), ('integrate(abs(x-1),x,0,3)', V, sp.Rational(5, 2)), ('integrate(floor(x),x,0,3)', V, 3),
    ('limit(sin(x)/x,x,0)', V, 1), ('limit((1+a/x)^x,x,inf)', V, sp.exp(a)), ('limit((exp(x)-1-x)/x^2,x,0)', V, half), ('limit(sqrt(x^2+x)-x,x,inf)', V, half), ('limit(x*ln(x),x,0,1)', V, 0), ('limit((sin(x)-x)/x^3,x,0)', V, -sp.Rational(1, 6)),
    ('limit(1/x,x,0,1)', V, oo), ('limit(1/x,x,0,-1)', V, -oo), ('limit(1/x^2,x,0)', V, oo), ('limit((x^n-1)/(x-1),x,1)', V, n), ('limit(x/(1+x),x,-inf)', V, 1), ('limit((1+x)^(1/x),x,0)', V, E), ('limit(abs(x)/x,x,0,-1)', V, -1),
    ('series(sin(x),x,0,5)', V, x - x**3 / 6 + x**5 / 120), ('series(exp(x),x,0,3)', V, 1 + x + x**2 / 2 + x**3 / 6), ('series(ln(x),x,1,2)', V, (x - 1) - (x - 1)**2 / 2),
    ('sum(k,k,1,n)', V, n * (n + 1) / 2), ('sum(k^2,k,1,n)', V, n * (n + 1) * (2 * n + 1) / 6), ('sum(1/k^2,k,1,inf)', V, pi**2 / 6), ('sum(1/2^k,k,0,inf)', V, 2), ('sum((-1)^k/k,k,1,inf)', V, -sp.log(2)), ('sum(r^k,k,0,n)', V, (sp.Symbol('r')**(n + 1) - 1) / (sp.Symbol('r') - 1)),
    ('sum(1/(k(k+1)),k,1,n)', V, n / (n + 1)), ('sum(1/k!,k,0,inf)', V, E), ('sum(k/2^k,k,1,inf)', V, 2), ('sum(k^3,k,1,10)', V, 3025), ('product(1+1/k,k,1,n)', V, n + 1), ('product(k,k,1,5)', V, 120)],
  'Differential Equations': [
    ("desolve(y''+4y=0,x,y)", DE, (lambda f: f.diff(x, 2) + 4 * f, 2)), ("desolve([y''+4y=0,y(0)=1,y'(0)=0],x,y)", V, sp.cos(2 * x)), ("desolve(y''-3y'+2y=exp(x),x,y)", DE, (lambda f: f.diff(x, 2) - 3 * f.diff(x) + 2 * f - sp.exp(x), 2)),
    ("desolve(y'=ky,t,y)", DE, (lambda f: f.diff(t) - k * f, 1)), ("desolve(y'=x/y,x,y)", DE, (lambda f: f.diff(x) - x / f, 1)), ("desolve(y'=y^2,x,y)", DE, (lambda f: f.diff(x) - f**2, 1)),
    ("desolve([y'=y(1-y),y(0)=1/2],x,y)", V, 1 / (1 + sp.exp(-x))), ("desolve(xy'+y=x^2,x,y)", DE, (lambda f: x * f.diff(x) + f - x**2, 1)), ("desolve(y''+2y'+5y=sin(x),x,y)", DE, (lambda f: f.diff(x, 2) + 2 * f.diff(x) + 5 * f - sp.sin(x), 2)),
    ("desolve(y''+2y'+y=0,x,y)", DE, (lambda f: f.diff(x, 2) + 2 * f.diff(x) + f, 2)), ("desolve(y'+y=x)", DE, (lambda f: f.diff(x) + f - x, 1)), ("desolve(y'=2y,y)", DE, (lambda f: f.diff(x) - 2 * f, 1)), ("desolve(y'''=y,x,y)", DE, (lambda f: f.diff(x, 3) - f, 3)),
    ('rsolve(u(n+1)=3u(n)+n,u(n),u(0)=1)', V, (5 * 3**n - 2 * n - 1) / 4), ('rsolve(u(n+1)=2u(n),u(n),u(0)=3)', V, 3 * 2**n)],
  'Transforms': [
    ('laplace(t^2exp(-at),t,s)', V, 2 / (s + a)**3), ('laplace(sin(at),t,s)', V, a / (s**2 + a**2)), ('laplace(sqrt(t),t,s)', V, sp.sqrt(pi) / 2 / s**sp.Rational(3, 2)), ('laplace(Heaviside(t-2),t,s)', V, sp.exp(-2 * s) / s), ('laplace(1,t,s)', V, 1 / s), ('laplace(exp(12t),t,s)', V, 1 / (s - 12)), ('laplace(t^5,t,s)', V, 120 / s**6), ('laplace(exp(2t)cos(5t),t,s)', V, (s - 2) / ((s - 2)**2 + 25)), ('laplace(cosh(3t),t,s)', V, s / (s**2 - 9)),
    ('ilaplace(1/(s^2+2s+5),s,t)', V, sp.exp(-t) * sp.sin(2 * t) / 2), ('ilaplace(1/s^3,s,t)', V, t**2 / 2), ('ilaplace(s/((s+1)(s^2+4)),s,t)', V, sp.cos(2 * t) / 5 + 2 * sp.sin(2 * t) / 5 - sp.exp(-t) / 5), ('ilaplace(exp(-2s)/s,s,t)', V, sp.Heaviside(t - 2)),
    ('fourier(exp(-t^2),t,w)', V, sp.sqrt(pi) * sp.exp(-w**2 / 4)), ('fourier(exp(-at^2),t,w)', V, sp.sqrt(pi / a) * sp.exp(-w**2 / 4 / a)),
    ('fseries(x^2,x,-pi,pi,3)', V, pi**2 / 3 - 4 * sp.cos(x) + sp.cos(2 * x) - 4 * sp.cos(3 * x) / 9), ('fseries(x,x,-pi,pi,2)', V, 2 * sp.sin(x) - sp.sin(2 * x)), ('fseries(abs(x),x,-pi,pi,3)', V, pi / 2 - 4 * sp.cos(x) / pi - 4 * sp.cos(3 * x) / 9 / pi),
    ('ztrans(n,n,z)', V, z / (z - 1)**2), ('ztrans(a^n,n,z)', V, z / (z - a)), ('invztrans(z/(z-1)^2,z,n)', V, n), ('invztrans(z/(z-a),z,n)', V, a**n)],
  'Matrices': [
    ('det([[a,b],[c,d]])', V, a * d - b * c), ('inverse([[a,b],[c,d]])', V, [[d / (a * d - b * c), -b / (a * d - b * c)], [-c / (a * d - b * c), a / (a * d - b * c)]]), ('rref([[1,2,3],[4,5,6]])', V, [[1, 0, -1], [0, 1, 2]]),
    ('rref([[1,2,1],[2,4,3]])', V, [[1, 2, 0], [0, 0, 1]]), ('rank([[1,2],[2,4]])', V, 1), ('transpose([[1,2,3],[4,5,6]])', V, [[1, 4], [2, 5], [3, 6]]), ('[[1,2],[3,4]]*[[0,1],[1,0]]', V, [[2, 1], [4, 3]]), ('[[1,1],[0,1]]^5', V, [[1, 5], [0, 1]]),
    ('eigenvalues([[2,1],[1,2]])', S, [1, 3]), ('eigenvalues([[a,b],[b,a]])', S, [a + b, a - b]), ('eigenvalues([[0,-1],[1,0]])', S, [I, -I]), ('eigenvectors([[2,1],[1,2]])', MAT, [[2, 1], [1, 2]]), ('eigenvectors([[4,1],[2,3]])', MAT, [[4, 1], [2, 3]]),
    ('diagonalise([[2,1],[1,2]])', MAT, [[2, 1], [1, 2]]), ('diagonalise([[4,1],[2,3]])', MAT, [[4, 1], [2, 3]]), ('jordan([[2,1],[0,2]])', MAT, [[2, 1], [0, 2]]), ('jordan([[3,1],[-1,1]])', MAT, [[3, 1], [-1, 1]]), ('lu([[1,2],[3,4]])', MAT, [[1, 2], [3, 4]]), ('lu([[0,1],[2,3]])', MAT, [[0, 1], [2, 3]]),
    ('qr([[1,2],[3,4]])', MAT, [[1, 2], [3, 4]]), ('dot([1,2,3],[a,b,c])', V, a + 2 * b + 3 * c), ('cross([1,2,3],[4,5,6])', V, [-3, 6, -3]), ('norm([3,4])', V, 5), ('norm([a,b])', V, sp.sqrt(a**2 + b**2)), ('charpoly([[1,2],[3,4]],x)', V, x**2 - 5 * x - 2)],
  'Number': [
    ('gcd(84,30)', V, 6), ('lcm(12,18)', V, 36), ('gcd(x^2-1,x^2-3x+2)', V, x - 1), ('isprime(97)', W, 'Prime'), ('isprime(91)', W, 'Not prime'), ('nextprime(100)', V, 101), ('mod(17,5)', V, 2), ('powmod(3,100,7)', V, pow(3, 100, 7)), ('invmod(3,11)', V, 4),
    ('egcd(240,46)', 'bezout', (240, 46, 2)), ('euler(36)', V, 12), ('idivis(12)', S, [1, 2, 3, 4, 6, 12]), ('nextprime(10^12)', V, sp.nextprime(10**12)), ('factor(2^32+1)', V, 2**32 + 1), ('comb(10,3)', V, 120), ('20!', V, sp.factorial(20))]}
NONE = [('integrate(1/x,x,-1,1)', 'diverges'), ('integrate(1/x,x,1,inf)', 'diverges'), ('integrate(tan(x),x,0,pi)', 'diverges'), ('integrate(1/(x-1),x,0,3)', 'diverges'), ('integrate(1/x^2,x,-1,1)', 'diverges'), ('integrate(1/(x*ln(x)),x,2,inf)', 'diverges'),
    ('integrate(1/(1+cos(x)),x,0,2pi)', 'diverges'), ('integrate(sin(x),x,0,inf)', 'No answer'), ('integrate(exp(-ax),x,0,inf)', 'Assume'), ('integrate(x^x,x)', 'No exact integral'),
    ('limit(abs(x)/x,x,0)', '-1 below, 1 above'), ('limit(1/x,x,0)', 'below'), ('limit(sin(1/x),x,0)', 'swinging'), ('limit(sin(x),x,inf)', 'swinging'), ('limit(tan(x),x,pi/2)', 'No limit'), ('limit(1/(1+exp(1/x)),x,0)', '1 below, 0 above'),
    ('sum(1/k,k,1,inf)', 'diverges'), ('sum((-1)^k,k,0,inf)', 'diverges'), ('sum(sin(k),k,1,inf)', 'diverges'), ('1/0', 'Undefined'), ('0/0', 'Undefined'), ('inf-inf', 'Undefined'), ('subst(1/x,x=0)', 'Undefined'), ('inverse([[1,2],[2,4]])', 'determinant is 0'),
    ('diagonalise([[2,1],[0,2]])', "can't be diagonalised"), ('invmod(2,4)', 'share a factor'), ('laplace(exp(t^2),t,s)', 'No '), ('laplace(1/t,t,s)', 'No '), ('laplace(exp(t^2/9),t,s)', 'No '), ('laplace(exp(t^2/50),t,s)', 'No '), ('fourier(exp(t),t,w)', 'No '), ('solve(ax>b,x)', 'one letter'), ("desolve(y'=sin(xy),x,y)", 'No solution')]


def shown_no(e): return e[0] != 'OK' and e[1] or ''


def looked(kind, right, got):
    """is the answer right? '' or what is wrong with it"""
    err, text, note, shown = got
    if kind == W: return '' if right in (text if err == 'OK' else text) else text
    if err != 'OK': return err + ' ' + text
    if 'UNREADABLE' in shown and kind != MAT: return 'what is shown can\'t be read back: ' + shown
    if kind == IN: return where(right, shown)
    v = tree(text)
    if kind == V:
        g, e = flat(v), flat(right)
        return '' if len(g) == len(e) and all(equal(i, j) for i, j in zip(g, e)) else text
    if kind == F:
        lo, hi = (.3, 2.7) if right is not None else (.05, .95)
        v = v.replace(sp.Abs, lambda e_: sp.sqrt(e_**2))     # (all real here)
        return '' if equal(sp.diff(v, x), right if right is not None else 1 / sp.sqrt(1 - x**2), lo=lo, hi=hi) else text
    if kind == S:
        g = v if isinstance(v, list) else [v]
        if right and isinstance(right[0], list) and g and not isinstance(g[0], list): g = [g]
        left = [flat(i) for i in right]
        for i in g:
            for j in left:
                if all(equal(p_, q_, lo=1.1, hi=1.9) for p_, q_ in zip(flat(i), j)): left.remove(j); break
            else: return 'not one of them: %s' % (i,)
        return '' if not left else 'not found: %s' % left
    if kind == 'turns':                                     # every root between -7 and 7, and nothing else
        got_ = sorted({round(float(sp.N(i.subs({n_: j for n_ in N}))), 7) for i in flat(v) for j in range(-12, 13)})
        got_ = [i for i in got_ if abs(i) < 7]
        f = sp.lambdify(x, right, 'mpmath')
        g, h = [], [mp.mpf(i) / 40 for i in range(-280, 281)]
        for i in h:
            try: rt = mp.findroot(f, i, tol=1e-18, maxsteps=30)
            except (ValueError, ZeroDivisionError): continue
            if isinstance(rt, mp.mpf) and abs(rt) < 7 and not any(abs(rt - j) < 1e-4 for j in g): g.append(rt)
        return '' if len(g) == len(got_) and all(abs(i - j) < 1e-4 for i, j in zip(sorted(g), got_)) else 'got %s, there are %s' % (got_, [float(i) for i in sorted(g)])
    if kind == DE:
        left, order = right
        for f in v if isinstance(v, list) else [v]:
            if len([1 for i in C if f.has(i)]) != order: return 'constants: ' + text
            if not equal(left(f) + 1, 1, lo=1.1, hi=1.4) and not equal(left(f.subs({i: -i for i in C})) + 1, 1, lo=1.1, hi=1.4): return text
        return ''
    if kind == 'bezout':
        i, j, g = [int(o) for o in flat(v)[:3]]
        i, j, g = (i, j, g) if i * right[0] + j * right[1] == g else (j, g, i)
        return '' if i * right[0] + j * right[1] == g == right[2] else text
    if kind == MAT: return parts(sp.Matrix(right), v, note, shown)
    return 'no such check'


def where(right, shown):
    """an inequality's answer as shown, x<-2 or x>2, against the question at places all over"""
    t = shown.replace('\x90', 'x').replace('\x10', '<=').replace('\x12', '>=').replace('\xe6O', 'pi').replace('^', '**').replace('\xe5\xc2', '**2').replace('\xb9', '/')
    t = re.sub(r'\bor\b', ' or ', t.replace('or', ' or ')).replace('ln', 'log')
    t = re.sub(r'(?<![<>=!])=', '==', t)
    t = re.sub(r'(\d)(sqrt|log|\()', r'\1*\2', t)
    for i in range(-400, 401):
        v = mp.mpf(i) / 64
        if bool(eval(t, {'sqrt': mp.sqrt, 'log': mp.log, 'e': mp.e, 'pi': mp.pi, 'x': v})) != bool(right(v)): return '%s at %s' % (t, v)
    return ''


def parts(A, v, note, shown):
    if ': [[' in shown:                                                                  # 3: [[1][1]], 1: ... , as columns
        v = [[tree(i), sp.Matrix([tree(j) for j in re.findall(r'\[([^][]+)\]', k_)])] for i, k_ in re.findall(r'([^:,]+): \[(.*?\])\]', shown)]
    v = [sp.Matrix(i) if isinstance(i, list) and i and isinstance(i[0], list) else i for i in v]
    if all(isinstance(i, sp.MatrixBase) for i in v) and len(v) == 2:
        p_, d_ = v
        zero = lambda M: all(equal(i + 1, 1) for i in M)
        if p_.shape == d_.shape == A.shape:
            if zero(p_ * d_ - A): return ''                                              # Q R
            for i, j in ((p_, d_), (d_, p_)):
                if equal(i.det(), 0): continue
                if zero(i * j * i.inv() - A) and (j.is_upper or j.is_lower): return ''   # P D P^-1
        return 'P and D: %s' % (v,)
    if all(isinstance(i, sp.MatrixBase) for i in v) and len(v) == 3:                     # P A = L U
        for i in (0, 1, 2):
            o = [j for j in range(3) if j != i]
            for l, u_ in (o, o[::-1]):
                if all(equal(e + 1, 1) for e in v[i] * A - v[l] * v[u_]) and v[l].is_lower and v[u_].is_upper and abs(v[i].det()) == 1: return ''
        return 'P, L, U: %s' % (v,)
    vals = []                                                                            # [value, vector] pairs
    for i in v:
        val, vec = i[0], sp.Matrix(flat(i[1]))
        if all(equal(e, 0) for e in vec) or not all(equal(e + 1, 1) for e in A * vec - val * vec): return 'no eigenvector: %s' % (i,)
        vals.append(val)
    e = [i for i, m_ in A.eigenvals().items()]
    return '' if len(vals) == len(e) and all(any(equal(i, j) for j in vals) for i in e) else 'values: %s' % vals


def sums():
    lines = [(m_, l, kind, right) for m_, rows in SUMS.items() for l, kind, right in rows]
    got = batch([i[1] for i in lines])
    for (m_, l, kind, right), g in zip(lines, got):
        try: wrong = looked(kind, right, g)
        except Exception as e_: wrong = '%s: %s in %s' % (type(e_).__name__, e_, g[1])
        check('%s: %s' % (m_, l), not wrong, wrong)
    got_no = batch([l for l, _ in NONE])
    for (l, why), g in zip(NONE, got_no): check('no answer: ' + l, g[0] != 'OK' and why in g[1], g[:2] + g[3:])
    # 3. asked in another order, with those that leave something behind in between
    order = [i[1] for i in lines if i[2] != W] + [l for l, _ in NONE]
    random.Random(3).shuffle(order)
    was = {i[1]: g for i, g in zip(lines, got)}
    was.update({l: g for (l, _), g in zip(NONE, got_no)})
    now = batch(order)
    odd = [(l, was[l][3] or was[l][1], g[3] or g[1]) for l, g in zip(order, now) if g[0] != was[l][0] or g[3] != was[l][3]]
    for l, i, j in list(odd):
        e_ = next(((kind, right) for m_, q_, kind, right in lines if q_ == l), None)     # (another way to write it is no fault)
        g = now[order.index(l)]
        try:
            if e_ and not looked(e_[0], e_[1], g): odd.remove((l, i, j))
        except Exception: pass
    check('the same answers in another order', not odd, odd[:4])
    # 4. without giac
    own = batch([i[1] for i in lines], SIM)
    ok = needs = 0
    for (m_, l, kind, right), g in zip(lines, own):
        if g[0] == 'ABSENT' or 'No answer that passed' in g[1]: needs += 1; continue
        if g[0] != 'OK': check('without giac: ' + l, kind == W and right in g[1], g); continue
        ok += 1
        try: wrong = looked(kind, right, g)
        except Exception as e_: wrong = '%s %s' % (type(e_).__name__, g)
        if kind == 'turns' or (wrong.startswith('not found') and 'nearest' in g[2]): wrong = ''     # (decimals, the 8 nearest 0: said in the note)
        if wrong: check('without giac: ' + l, False, (wrong, g[2]))
    check('without giac: enough is answered (%d, %d need it)' % (ok, needs), ok >= 100, ok)
    for (l, why), g in zip(NONE, batch([l for l, _ in NONE], SIM)): check('without giac, no answer: ' + l, g[0] != 'OK', g)


# --- 5. the menus -------------------------------------------------------------------------------------------------------------------------------------------
def page(lines, sim=SIMG, **env):
    """[(kind, answer)] of a CAS page's lines, from its text"""
    f = os.path.join(TMP, 'page%d.md' % next(COUNT))
    open(f, 'w').write('= letters\n' + ''.join('= %s\n' % l for l in lines))
    o = subprocess.run([sim, '--doc', f], capture_output=True, timeout=600, env=dict(ENV, **env)).stdout.decode('utf-8', 'replace')
    d = {int(m_[1]): (m_[2], m_[3].strip()) for m_ in re.finditer(r'^(\d+) (\w+) ?(.*)$', o, re.M)}
    return [d.get(i + 2, ('', 'NOTHING')) for i in range(len(lines))]


def menus():
    f = os.path.join(TMP, 'menus')
    open(f, 'w').write('#menus\n')
    rows = [l.split('\t') for l in subprocess.run([SIMG, '--cw', f], capture_output=True, env=ENV).stdout.decode('latin-1').split('\n') if l.count('\t') == 4]
    for r_ in rows: r_[3] = r_[3].encode('latin-1').decode('utf-8')
    items, eg = [r_ for r_ in rows if r_[0] != 'Example'], [r_ for r_ in rows if r_[0] == 'Example']
    check('menus: eight by task, over 60 rows, over 110 commands with an example', len({r_[0] for r_ in items}) == 8 and len(items) >= 60 and len(eg) >= 110, (len(items), len(eg)))
    check('menus: 12 rows at most in the longest but one', sorted([r_[0] for r_ in items].count(m_) for m_ in {r_[0] for r_ in items})[-2] <= 13)
    bad = [r_[1:4] for r_ in rows if r_[2][0] != '#' and r_[4].split()[0] != '1']
    check('menus, examples: the page writes and reads each as typed', not bad, bad)
    bad = [r_[1:4] for r_ in items if '|' in r_[2][:-1] and r_[4].split()[1] != '1']
    check('menus: the cursor is where the sum goes', not bad, bad)
    cmds = {r_[1] for r_ in eg}
    bad = [r_[1] for r_ in items if '(' in r_[2] and r_[2][0] != '#' and r_[2].split('(')[0] not in cmds and r_[2] != 'f(x)=|']
    check('menus: each command has its help and its example', not bad, bad)
    eg = [r_ for r_ in eg if r_[1] != 'assume']
    got = page([r_[3] for r_ in eg])
    bad = [(r_[3], g) for r_, g in zip(eg, got) if '| ' not in ' ' + g[1] or ' ! ' in ' %s ' % g[1]]
    check('examples: every one is answered on a page', not bad, bad)


# --- 6. the page ----------------------------------------------------------------------------------------------------------------------------------------------
def on_page(name, lines, *want, **env):
    got = [g[1] for g in page(lines, **env)]
    for i, w_ in want: check('page, %s: %s' % (name, lines[i]), re.fullmatch(w_, got[i]) if isinstance(w_, str) else w_(got[i]), got[i])


def pages():
    on_page('names', ['A = 3', 'integrate(A*x,x,0,2)', 'f(x) = x^2+A', 'diff(f(x),x)', 'solve(x^2=A,x)', 'x = 5', 'diff(x^2,x)', 'x+1', 'B = [[2,1],[1,2]]', 'det(B)', 'K*B'],
            (1, r'\| 6'), (3, r'\| 2x'), (4, r'.*sqrt\(3\).*'), (6, r'\| 2x'), (7, r'\| 6'), (9, r'\| 3'), (10, r'.*2K.*'))
    on_page('assumed', ['sqrt(K^2)', 'assume K>0', 'sqrt(K^2)', 'integrate(exp(-K*x),x,0,inf)', 'assume N,integer', 'sin(N*pi)', 'cos(2N*pi)'],
            (0, r'\| \|K\||\| abs\(K\)'), (2, r'\| K'), (3, r'\| 1/K'), (5, r'\| 0'), (6, r'\| 1'))
    on_page('nothing assumed goes on', ['integrate(exp(-x),x,0,inf)', 'sqrt(x^2)', 'integrate(1/x^2,x,1,inf)', 'simplify(sqrt(x^2))'], (0, r'\| 1'), (1, r'\| .*(abs|\|).*'), (3, r'\| .*(abs|\|).*'))
    on_page('no answer', ['1/0', 'integrate(1/x,x,0,1)', 'BinomialCD(3)', 'solve(x=x+1,x)', '2+2'], (0, lambda g: '!' in g and 'ndefined' in g), (1, lambda g: 'diverges' in g), (2, lambda g: '!' in g), (3, lambda g: g.startswith('| No')), (4, r'\| 4'))
    no = page(['laplace(sin(T),T,S)', 'expand((x+1)^2)', 'jordan([[2,1],[0,2]])'], SIM)
    check('page, no giac: says which file is missing, the rest works', 'CGGIAC.CGP' in no[0][1] and no[1][1].startswith('| x') and 'CGGIAC.CGP' in no[2][1], no)
    ours = ['2A+A', 'expand((x+1)^2)', 'sqrt(2)+sqrt(8)', 'solve x^2=C', 'solve sin(x)=1/2', 'x^2 > 4', 'diff(x^3*A,x)', '1/x+1/A']
    no, less = page(ours, SIM), page(ours, SIM, SIM_NOPART='casapp')
    check('page, no giac: all that it does without CGCAS.CGP', no[0][1] == '| 3A' and all('| ' in g_[1] for g_ in no) and no == less, (no, less))


def store(**files):
    d_ = tempfile.mkdtemp(dir=TMP)
    os.mkdir(d_ + '/My files')
    for n_, t_ in files.items(): open('%s/My files/%s.md' % (d_, n_.replace('_', ' ')), 'w').write(t_)
    return d_


def keys(line, d_, sim=SIMG, **env):
    p_ = subprocess.run([sim] + line.split(), capture_output=True, timeout=300, env=dict(ENV, **{'SIM_APP': 'os', 'SIM_STORE': d_, 'SIM_TEXTLOG': '1', 'SIM_MATHLOG': '1', 'SIM_CASHOME': '1', **env}))      # CAS (Experimental) is off by default: on here
    if p_.returncode < 0: check('keys: ' + line, False, 'crash %d' % p_.returncode)
    return [x_ for x_ in re.split(r'^KEY ', p_.stderr.decode('latin-1'), flags=re.M)], p_.stdout


def text_of(d_, n_='CAS'):
    try: return open('%s/My files/%s.md' % (d_, n_)).read()
    except OSError: return None


CAS = 'SHIFT CATALOG SQRT XTT MUL '                     # HOME's search: C A S
DERIV = 'CATALOG 3 1 XTT SQUARE EXE '                   # Calculus > Derivative


# --- Working, line by line: each one worked out again here ------------------------------------------------------------------------------------------
def linear(t_):
    """a line of the log as SymPy's: 2D maths written along the line"""
    t_ = t_.replace('\\x90', 'x').replace('\\xb9', '/').replace('\\xa9', '*').replace('\\x87', '-').replace('\\xe5\\xca', '**-1')
    t_ = re.sub(r'\\xe5\\xc([0-9])', r'**\1', t_).replace('^', '**')
    t_ = re.sub(r'\be\*\*', 'exp1**', t_)
    t_ = re.sub(r'(?<![a-z0-9])(\d+)(?=[a-z(])', r'\1*', t_)
    t_ = re.sub(r'\)(?=[a-z0-9(])', ')*', t_)
    t_ = re.sub(r'\b([a-z])([a-z])\b', r'\1*\2', t_)
    t_ = re.sub(r'\b([a-z])\(', r'\1*(', t_)
    t_ = re.sub(r'(?<![\w.])(\d+)(?![\w.])', r'Integer(\1)', t_)
    return eval(t_, {'__builtins__': {}, 'Integer': sp.Integer}, dict(NAMES, exp1=E))


def working(line):
    s_, _ = keys(CAS + 'OK DOWN OK DOWN TOOLS 2', store(CAS='= letters\n= %s\n' % line))
    return [l[5:] for l in ''.join(s_).split('\n') if l.startswith('WORK ')]


def grid(l): return sp.Matrix([[linear(v) for v in row_.split(',')] for row_ in l[2:-2].split('][')])


def rows_wrong(M, lines):
    """what is wrong in the steps of a row reduction that starts at M; M is as they leave it"""
    for l in lines:
        g = re.match(r'(Swap) Row (\d) and Row (\d)$|(Divide|Multiply) Row (\d) by (.*)$|Row (\d) ([+-]) (?:(.*)\\xa9)?Row (\d)$', l)
        if g and g.group(1): M.row_swap(int(g.group(2)) - 1, int(g.group(3)) - 1)
        elif g and g.group(4): v = linear(g.group(6)); M[int(g.group(5)) - 1, :] = M[int(g.group(5)) - 1, :] * (1 / v if g.group(4) == 'Divide' else v)
        elif g: M[int(g.group(7)) - 1, :] = M[int(g.group(7)) - 1, :] + (1 if g.group(8) == '+' else -1) * (linear(g.group(9)) if g.group(9) else 1) * M[int(g.group(10)) - 1, :]
        elif l.startswith('[['):
            if grid(l) != M: return 'not the matrix after these steps: ' + l
        elif l not in ('It is reduced already', 'The identity beside it:', 'The inverse is the right half'): return 'what is ' + l
    return ''


def steps():
    g = random.Random(7)
    entry = lambda: g.choice((0, 1, 1, 2, 3, -1, -2, 4, 5, -3, 7, sp.Rational(1, 2), sp.Rational(-2, 3)))
    def made(r_, c_): return sp.Matrix(r_, c_, lambda i, j: entry())
    typed = lambda M: '[' + ','.join('[' + ','.join('%s' % v for v in M.row(i)) + ']' for i in range(M.rows)) + ']'
    def reduced(M):
        w_ = working('rref(%s)' % typed(M))
        got = M.copy()
        return 'rref', M, w_, not w_ and 'none' or rows_wrong(got, w_) or got != M.rref()[0] and 'it ends at %s' % got
    def inverse(M):
        w_ = working('inverse(%s)' % typed(M))
        if not w_: return 'inverse', M, w_, M.det() and 'none'
        if M.rows == 2:
            q_ = [grid(l) for l in w_ if l.startswith('[[')]
            return 'inverse', M, w_, (q_[0] != M.adjugate() or q_[-1] != M.inv() or w_[1] != 'det=' + w_[1][4:] or linear(w_[1][4:]) != M.det() or linear(w_[0][10:]) != M.det()) and 'wrong'
        got = M.row_join(sp.eye(M.rows))
        return 'inverse', M, w_, rows_wrong(got, w_) or got != sp.eye(M.rows).row_join(M.inv()) and 'it ends at %s' % got
    def det(M):
        w_ = working('det(%s)' % typed(M))
        if not w_: return 'det', M, w_, 'none'
        bad_ = [l for l in w_ if l.startswith('det=') and linear(l.split('=')[-1]) != M.det()]
        if M.rows == 3:
            for j, l in enumerate(w_[1:4]):
                sum_, val_ = l.split(': ')[1].split('=')
                if not l.startswith('Without row 1, column %d: ' % (j + 1)) or linear(sum_) != M.minor(0, j) or linear(val_) != M.minor(0, j): bad_.append(l)
        return 'det', M, w_, bad_
    jobs = [(reduced, made(*g.choice(((2, 3), (3, 3), (3, 4), (2, 2), (4, 5), (3, 2))))) for _ in range(26)] + [(reduced, sp.Matrix([[1, 0, 2], [0, 1, 3]])), (reduced, sp.Matrix([[1, 2, 3], [2, 4, 6], [1, 1, 1]]))]
    jobs += [(inverse, made(n_, n_)) for n_ in (2,) * 8 + (3,) * 8 + (4,) * 3] + [(det, made(n_, n_)) for n_ in (2,) * 6 + (3,) * 8]
    with ThreadPoolExecutor(6) as pool: res = list(pool.map(lambda j: j[0](j[1]), jobs))
    for name, M, w_, bad_ in res: check('Working, %s of %s: every step' % (name, M.tolist()), not bad_, '%s %s' % (bad_, w_))
    t_, s1 = sp.Symbol('t'), sp.Symbol('s')
    pos = {v: sp.Symbol(str(v), positive=True) for v in (t_, s1, a, b)}
    lap = lambda f: sp.laplace_transform(sp.sympify(f).subs(pos), pos[t_], pos[s1], noconds=True)
    def transform(f):
        w_ = working('laplace(%s,T,S)' % f)
        if not w_ or w_[0] != 'Each part from the table:': return f, w_, 'none'
        F, G, all_ = None, None, []
        for l in w_[1:]:
            if ' gives ' in l:
                if G is not None: all_.append(G)
                F, G = [linear(v) for v in l.split(' gives ')]
            elif l.startswith('With '):
                p_, z_, G = re.match(r'With (.*), (.*) for s: (.*)$', l).groups()
                p_, z_, G, was = linear(p_), linear(z_), linear(G), G and F
                F = p_ * F
                if not equal(p_, sp.exp((s1 - z_) * t_)): return f, w_, l
            elif l.startswith('Times '): F, G = F * linear(l[6:]), G * linear(l[6:])
            elif l in ('Added:', 'So:'): all_.append(G); G = None; continue
            elif G is None: return f, w_, not equal(linear(l), sum(all_), lo=5, hi=9) and l
            if not equal(lap(F), G.subs(pos), lo=5, hi=9): return f, w_, l
        return f, w_, False
    with ThreadPoolExecutor(6) as pool:
        res = list(pool.map(transform, ['T^2', '5', 'T', 'exp(-T)', 'exp(3T)', 'sin(2T)', 'cos(T)', 'sin(A*T)', 'cos(B*T)*exp(-T)', '3T^2-2exp(-3T)*cos(2T)+5', 'T^4/8', 'exp(A*T)*T^3/2', '2sinh(3T)-cosh(T)',
            'A*T+B', 'exp(-2T)*sin(5T)', '1-exp(-T/2)', '-T*exp(-A*T)', '4T^3-6T+1', 'exp(T)+exp(-T)', '7sin(T/3)']))
    for f, w_, bad_ in res: check('Working, laplace of %s: every line' % f, not bad_, '%s %s' % (bad_, w_))
    for f in ('laplace(T*sin(T),T,S)', 'laplace(sqrt(T),T,S)', 'det([[A,2],[3,4]])', 'rref([[A,1],[1,1]])', 'eigenvalues([[2,1],[1,2]])'): check('no Working for %s rather than a wrong one' % f, not working(f))


def screens():
    d_ = store()
    s_, _ = keys(CAS, d_)
    check('HOME: the search finds CAS, though the icon is off', 'CAS' in s_[-1], s_[-1])
    first = next((i for i, l in enumerate(re.findall(r'^TEXT \d+ (?:72|97|122|147|172) (.*)$', s_[-1], re.M)) if re.match(r'CAS\b', l)), 9)
    check('... first', first == 0, s_[-1])
    for w in ('EIGENVALUES', 'EIGENVECTORS', 'SYSTEM', 'COMPUTER', 'MATRIX', 'INTEGRAL', 'DIFFERENTIATE', 'SIMPLIFY'):      # (what has a screen of its own opens that, whatever subjects are on)
        for more in ({}, {'SIM_BOARD': '2'}):
            s_, _ = keys('CATALOG ' + ' '.join(LET[c] for c in w), store(), **more)
            check('%s%s: CAS is not among what it finds' % (w, more or ''), 'Search: ' + w in s_[-1] and not re.search(r'^TEXT \d+ \d+ CAS\b', s_[-1], re.M), s_[-1])
    s_, _ = keys(CAS + 'OK', d_)
    check('opened: an empty page of letters that says where to begin', 'CAS' in s_[-1] and 'Letters stay letters' in s_[-1] and 'CATALOG has the sums, by task' in s_[-1], s_[-1])
    check('... its file is there', text_of(d_) == '= letters\n', text_of(d_))
    s_, _ = keys(CAS + 'OK ' + DERIV + 'HOME', d_)
    check('a derivative by the menu', re.search(r'MATH 3\d\d \d+ 2\\x90', ''.join(s_[-2:])), s_[-2:])
    check('... is kept in its file', (text_of(d_) or '').startswith('= letters\n= diff'), text_of(d_))
    s_, _ = keys(CAS + 'OK', d_)
    check('then: New Page, or that one', 'New Page' in s_[-1] and s_[-1].count('CAS') >= 1, s_[-1])
    keys(CAS + 'OK OK 2 EXE HOME', d_)
    check('... a new one has its own name', '= 2' in (text_of(d_, 'CAS 2') or '') and text_of(d_).count('\n') == 2, (text_of(d_), text_of(d_, 'CAS 2')))
    d_ = store()
    keys(CAS + 'OK ' + DERIV + '3 PLUS 4 SHIFT AC', d_)
    check('switched off in the middle of a line: all of it is there', '3+4' in (text_of(d_) or '').replace(' ', '') and 'diff' in text_of(d_), text_of(d_))
    d_ = store()
    s_, _ = keys(CAS + 'OK SHIFT CATALOG RPAR XTT 4', d_)
    check('SHIFT CATALOG: all commands, found by letters, with an example', 'Search: lap' in s_[-1] and 'laplace' in s_[-1] and 'Example: ' in s_[-1], s_[-1])
    s_, _ = keys(CAS + 'OK SHIFT CATALOG RPAR XTT 4 FORMAT', store())
    check('... FORMAT types the example', 'laplace(' in s_[-1], s_[-1])
    s_, _ = keys(CAS + 'OK SHIFT CATALOG RPAR XTT 4 OK', store())
    check('... OK the command, its help under it', 'laplace(,T,S)' in s_[-1] and 'Example: laplace' in s_[-1], s_[-1])
    s_, _ = keys(CAS + 'OK SHIFT CATALOG RPAR XTT 4 FORMAT EXE', store())
    check('... and EXE answers it', re.search(r'MATH \d+ \d+ .*S\+2', s_[-1]), s_[-1])
    s_, _ = keys(CAS + 'OK SHIFT CATALOG RPAR XTT 4 FORMAT EXE', store(), SIM_NOPART='giac')
    check('without CGGIAC.CGP: says so in the line', "Needs giac: CGGIAC.CGP isn't here" in s_[-1], s_[-1])
    s_, _ = keys(CAS, store(), SIM_NOPART='casapp')
    check('without CGCAS.CGP: not found', not re.search(r'^TEXT \d+ \d+ CAS$', s_[-1], re.M), s_[-1])
    s_, _ = keys(CAS + 'OK 1 FRAC 3 EXE UP FORMAT', store())
    check('FORMAT: the decimal of a line', '0.333333' in s_[-1], s_[-1])
    s_, _ = keys(CAS + 'OK 1 FRAC 3 EXE UP FORMAT FORMAT', store())
    check('... and back', '0.333333' not in s_[-1], s_[-1])
    s_, _ = keys(CAS + 'OK DOWN OK', store(CAS='= letters\n= eigenvalues([[2,1],[1,2]])\n= factor(x^3-A^3)\n'))
    check('ax, not xa', re.search(r'\\x90\\xe5\\xc2\+a\\x90\+a', s_[-1]), s_[-1])
    one = store(CAS='= letters\n= integrate(x*exp(x),x)\n')
    s_, _ = keys(CAS + 'OK DOWN OK DOWN TOOLS DOWN OK', one)
    check('TOOLS: Show Working', 'Working' in s_[-1] and len(re.findall('^MATH', s_[-1], re.M)) >= 2, s_[-1])
    # between a page and Calculate, both ways; a graph; a matrix
    s_, _ = keys(CAS + 'OK DOWN OK DOWN TOOLS 3 OK HOME 1 SHIFT DOT PLUS 1 EXE', store(CAS='= letters\n= integrate(x*exp(x),x)\n'))
    check('Copy Answer, SHIFT . in Calculate: the sum goes on there', re.search(r'^MATH 3\d\d \d+ 0$', s_[-1], re.M) and re.search(r'^MATH -?\d+ \d+ \(.*1\).*\+1$', s_[-1], re.M), s_[-1])
    d_ = store(CAS='= letters\n= A^2-B^2\n')
    s_, _ = keys('1 1 XTT SQUARE PLUS 3 XTT EXE TOOLS 9 2 HOME ' + CAS + 'OK DOWN OK', d_)
    check('Copy to Document, from Calculate to the page', (text_of(d_) or '').startswith('= letters\n= A^2-B^2\n= ') and len(text_of(d_).split('\n')) == 4, (text_of(d_), s_[-1]))
    s_, _ = keys(CAS + 'OK DOWN OK', store(CAS='= letters\n= A=2\n= graph A*x^2-3, 2x from -5 to 5\n'))
    check('a graph on the page, with a letter that has a value', 'Graph' in s_[-1] and 'no value' not in s_[-1], s_[-1])
    s_, _ = keys(CAS + 'OK DOWN OK', store(CAS='= letters\n= graph B*x^2 from -5 to 5\n'))
    check('... one without a value: says which letter', 'b has no value here' in s_[-1], s_[-1])
    off, on = keys('LEFT', store(), SIM_CASHOME='0')[1], keys('LEFT', store(), SIM_CASHOME='1')[1]
    check('the icon off: HOME is as it was; on: it has one more', off != on)
    s_, _ = keys('LEFT LEFT OK', store(), SIM_CASHOME='1')
    check('... and OK on it opens CAS', 'Letters stay letters' in s_[-1], s_[-1])
    check('+ off: no CAS anywhere', keys('LEFT', store(), SIM_CASHOME='1', SIM_VANILLA='1')[1] == keys('LEFT', store(), SIM_VANILLA='1')[1])


if __name__ == '__main__':
    sums()
    menus()
    pages()
    steps()
    screens()
    shutil.rmtree(TMP, ignore_errors=True)
    print('passed %d of %d' % (passed, total))
    sys.exit(passed != total)
