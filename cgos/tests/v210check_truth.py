#!/usr/bin/env python3
"""The verdicts of v210check_pairs.txt worked out apart from the calculator's own checker (src/chk.c): another reader, other numbers
(numpy to look for solutions, mpmath with 40 figures to decide), nothing shared but the format of a line.

    v210check_truth.py                      # every pair of the file: is the verdict written there the right one?
    v210check_truth.py --judge < pairs      # line1|line2|step|from|to|deg on stdin -> Y, A, N, ? (cannot be said) or ! (not readable)
"""
import os, re, sys
import numpy as np
np.seterr(all='ignore')
import mpmath as mp
mp.mp.dps = 40
FNS = 'asinh acosh atanh asin acos atan sinh cosh tanh sin cos tan cosec sec cot ln log exp sqrt abs'.split()
TOK = re.compile(r'\s*(And|Or|asinh|acosh|atanh|asin|acos|atan|sinh|cosh|tanh|cosec|sin|cos|tan|sec|cot|ln|logb|log|exp|sqrt|abs|root|integrate|integ|diff|pi|theta'
                 r'|<=|>=|[<>=,()+\-*/^~!]|\d*\.\d+|\d+\.?|[A-Zexr])')

class Bad(Exception): pass

def tokens(s):
    out, i = [], 0
    while i < len(s):
        m = TOK.match(s, i)
        if not m: raise Bad(s[i:])
        out.append(m.group(1)); i = m.end()
    return out

class Reader:
    def __init__(self, s): self.t, self.i = tokens(s), 0
    def peek(self): return self.t[self.i] if self.i < len(self.t) else ''
    def next(self): self.i += 1; return self.t[self.i - 1]
    def want(self, c):
        if self.peek() != c: raise Bad('want ' + c)
        self.i += 1
    def sum(self):
        v = self.term()
        while self.peek() in ('+', '-'): v = (self.next(), v, self.term())
        return v
    def term(self):
        v = self.product()
        while self.peek() in ('*', '/'): v = (self.next(), v, self.product())
        return v
    def starts(self):
        p = self.peek()
        return p == '(' or p in FNS or p in ('root', 'logb', 'integ', 'integrate', 'diff', 'pi', 'theta') or re.fullmatch('[A-Zexr]', p)
    def product(self):
        v = self.signed()
        while self.starts(): v = ('*', v, self.signed())
        return v
    def signed(self):
        if self.peek() in ('-', '~'): self.next(); return ('neg', self.signed())
        if self.peek() == '+': self.next(); return self.signed()
        b = self.atom()
        if self.peek() == '^':
            self.next()
            if self.peek() == '(': self.next(); e = self.sum(); self.want(')')
            else: e = self.signed()
            b = ('^', b, e)
        return b
    def args(self, n):
        self.want('('); out = [self.sum()]
        while len(out) < n: self.want(','); out.append(self.sum())
        self.want(')'); return out
    def atom(self):
        p = self.next() if self.peek() else ''
        if re.fullmatch(r'\d*\.?\d+|\d+\.', p): return ('num', p)
        if p == '(': v = self.sum(); self.want(')'); return v
        if p in FNS: return ('fn', p, self.args(1)[0])
        if p in ('root', 'logb'): return (p, *self.args(2))
        if p == 'integ': return ('integ', *self.args(3))
        if p in ('integrate', 'diff'): return (p, *self.args(2))
        if p == 'pi': return ('pi',)
        if p == 'e': return ('e',)
        if p == 'theta' or re.fullmatch('[A-Zxr]', p or '?'): return ('var', p)
        raise Bad(p)

def letters(t):
    if t[0] == 'var': return {t[1]}
    if t[0] == 'integ': return (letters(t[1]) - {'x'}) | letters(t[2]) | letters(t[3])
    return set().union(set(), *(letters(a) for a in t[1:] if isinstance(a, tuple)))
def has(t, op): return t[0] == op or any(has(a, op) for a in t[1:] if isinstance(a, tuple))
TRIG = {'sin', 'cos', 'tan', 'sec', 'cosec', 'cot'}
def trig(t): return (t[0] == 'fn' and t[1] in TRIG and bool(letters(t))) or any(trig(a) for a in t[1:] if isinstance(a, tuple))

nan = float('nan')
class Num:                                  # numpy: many places at once
    pi, e = np.pi, np.e
    @staticmethod
    def num(s): return float(s)
    @staticmethod
    def power(a, b, const):
        if const is not None:
            for q in range(1, 13):
                if abs(const * q - round(const * q)) < 1e-12 * q:
                    p = round(const * q)
                    m = np.power(np.abs(a), const)
                    m = np.where((np.asarray(a) == 0) & (p <= 0), nan, m) if p else np.where(np.asarray(a) == 0, nan, 1.0)
                    return np.where(np.asarray(a) >= 0, m, nan if q % 2 == 0 else (-m if p % 2 else m))
        return np.where(np.asarray(a) > 0, np.power(np.where(np.asarray(a) > 0, a, 1), b), nan)
    @staticmethod
    def fn(f, a, unit):
        a = np.asarray(a, float)
        if f in TRIG:
            s, c = np.sin(a * unit), np.cos(a * unit)
            return {'sin': lambda: s, 'cos': lambda: c, 'tan': lambda: s / c, 'sec': lambda: 1 / c, 'cosec': lambda: 1 / s, 'cot': lambda: c / s}[f]()
        r = {'ln': np.log, 'log': np.log10, 'exp': np.exp, 'sqrt': np.sqrt, 'abs': np.abs, 'asin': np.arcsin, 'acos': np.arccos, 'atan': np.arctan, 'sinh': np.sinh, 'cosh': np.cosh,
             'tanh': np.tanh, 'asinh': np.arcsinh, 'acosh': np.arccosh, 'atanh': np.arctanh}[f](a)
        r = np.where(np.isinf(r), nan, r)
        return r / unit if f in ('asin', 'acos', 'atan') else r
class Fine:                                 # mpmath: one place, 40 figures. None: no value
    pi, e = mp.pi, mp.e
    num = staticmethod(mp.mpf)
class NoValue(Exception): pass
def fine(t, v, unit):
    op = t[0]
    f = lambda a: fine(a, v, unit)
    if op == 'num': return mp.mpf(t[1])
    if op == 'pi': return +mp.pi
    if op == 'e': return +mp.e
    if op == 'var': return v[t[1]]
    if op == 'neg': return -f(t[1])
    if op == '+': return f(t[1]) + f(t[2])
    if op == '-': return f(t[1]) - f(t[2])
    if op == '*': return f(t[1]) * f(t[2])
    if op == '/':
        a, b = f(t[1]), f(t[2])
        if abs(b) < mp.mpf(10) ** -30: raise NoValue
        return a / b
    if op in ('^', 'root'):
        a, b = (f(t[1]), f(t[2])) if op == '^' else (f(t[2]), 1 / f(t[1]))
        if abs(a) < mp.mpf(10) ** -28:
            if b <= 0: raise NoValue
            return mp.mpf(0)
        if a > 0: return a ** b
        if letters(t[2] if op == '^' else t[1]): raise NoValue
        for q in range(1, 13):
            if abs(b * q - mp.nint(b * q)) < mp.mpf(10) ** -30:
                if q % 2 == 0: raise NoValue
                m = (-a) ** b
                return -m if int(mp.nint(b * q)) % 2 else m
        raise NoValue
    if op == 'logb':
        a, b = f(t[1]), f(t[2])
        if a <= 0 or b <= mp.mpf(10) ** -28 or a == 1: raise NoValue
        return mp.log(b) / mp.log(a)
    if op == 'integ':
        lo, hi = f(t[2]), f(t[3])
        return mp.quad(lambda x: fine(t[1], {**v, 'x': x}, unit), [lo, hi])
    if op == 'diff': return mp.diff(lambda x: fine(t[1], {**v, t[2][1]: x}, unit), v[t[2][1]])
    if op == 'integrate': raise Bad('integral')
    if op == 'fn':
        n, a = t[1], f(t[2])
        if n in TRIG:
            s, c = mp.sin(a * unit), mp.cos(a * unit)
            if n == 'sin': return s
            if n == 'cos': return c
            p, q = {'tan': (s, c), 'sec': (1, c), 'cosec': (1, s), 'cot': (c, s)}[n]
            if abs(q) < mp.mpf(10) ** -28: raise NoValue
            return p / q
        if n in ('ln', 'log'):
            if a <= mp.mpf(10) ** -28: raise NoValue
            return mp.log(a) if n == 'ln' else mp.log10(a)
        if n == 'sqrt':
            if a < -mp.mpf(10) ** -28: raise NoValue
            return mp.sqrt(max(a, 0))
        if n == 'abs': return abs(a)
        r = getattr(mp, n)(a)
        if isinstance(r, mp.mpc):
            if abs(r.imag) > 1e-25: raise NoValue
            r = r.real
        return r / unit if n in ('asin', 'acos', 'atan') else r
    raise Bad(op)
def many(t, v, unit):
    op = t[0]
    f = lambda a: many(a, v, unit)
    if op == 'num': return float(t[1])
    if op == 'pi': return np.pi
    if op == 'e': return np.e
    if op == 'var': return v[t[1]]
    if op == 'neg': return -f(t[1])
    if op == '+': return f(t[1]) + f(t[2])
    if op == '-': return f(t[1]) - f(t[2])
    if op == '*': return f(t[1]) * f(t[2])
    if op == '/':
        b = np.asarray(f(t[2]), float)
        return f(t[1]) / np.where(b == 0, nan, b)
    if op == '^': b = f(t[2]); return Num.power(f(t[1]), b, None if letters(t[2]) else float(b))
    if op == 'root': b = 1 / f(t[1]); return Num.power(f(t[2]), b, None if letters(t[1]) else float(b))
    if op == 'logb': return Num.fn('ln', f(t[2]), 1) / Num.fn('ln', f(t[1]), 1)
    if op == 'fn': return Num.fn(t[1], f(t[2]), unit)
    raise Bad(op)

class Line:
    """expr: an expression; else groups: [[(rel, left, right) ...] ...], one group or the other"""
    def __init__(self, s):
        self.pm = '\x60pm' in s
        parts = [s.replace('\x60pm', '+'), s.replace('\x60pm', '-')] if self.pm else [s]
        self.groups, self.expr = [], None
        for p in parts: self.read(p)
        ts = [x for g in self.groups for r in g for x in r[1:]] + ([self.expr] if self.expr else [])
        self.has = set().union(*(letters(t) for t in ts))
        self.trig = any(trig(t) for t in ts)
        self.calculus = any(has(t, o) for t in ts for o in ('integ', 'integrate', 'diff'))
        self.dec = '.' in s
    def read(self, s):
        r = Reader(s)
        first = r.sum()
        if not r.peek(): self.expr = first; return
        groups, commas, lead = [[]], False, None
        left = first
        while True:
            if r.peek() in ('=', '<', '>', '<=', '>='):
                k = 0
                a = left
                while r.peek() in ('=', '<', '>', '<=', '>='):
                    op = r.next(); b = r.sum(); groups[-1].append((op, a, b))
                    if lead is None: lead = (op, a)
                    a = b
            elif lead and commas: groups[-1].append((lead[0], lead[1], left))
            else: raise Bad(s)
            if not r.peek(): break
            c = r.next()
            if c == 'And': pass
            elif c in ('Or', ','): groups.append([]); commas |= c == ','
            else: raise Bad(c)
            left = r.sum()
        if commas:
            ls = [g[0][1] for g in groups]
            if any(l != ls[0] for l in ls) and len(set().union(*(letters(x) for g in groups for q in g for x in q[1:]))) > 1: groups = [[q for g in groups for q in g]]
        self.groups += groups

EPS = mp.mpf(10) ** -18
def true_at(line, v, unit, loose=False):
    for g in line.groups:
        ok = True
        for op, a, b in g:
            try: x, y = fine(a, v, unit), fine(b, v, unit)
            except (NoValue, ZeroDivisionError, OverflowError): ok = False; break
            d = x - y
            z = abs(d) < (mp.mpf(10) ** -14 if loose else EPS * min(1, abs(x) + abs(y)) + mp.mpf(10) ** -32)
            if not {'=': z, '<': d < 0 and not z, '>': d > 0 and not z, '<=': d < 0 or z, '>=': d > 0 or z}[op]: ok = False; break
        if ok: return True
    return False
def places(line, s, v, unit, lo, hi):
    """every number for s where this line may begin or stop to be true"""
    if lo is None:
        g = np.concatenate([np.linspace(-60, 60, 48001), np.geomspace(60, 5000, 6000), -np.geomspace(60, 5000, 6000), np.geomspace(1e-7, 1e-2, 400), -np.geomspace(1e-7, 1e-2, 400)])
        if line.trig: g = np.concatenate([g, np.linspace(-800, 800, 64001)])
    else: g = np.linspace(lo - (hi - lo) * .01, hi + (hi - lo) * .01, 40001)
    g = np.unique(g)
    out = []
    env = {k: float(x) for k, x in v.items()}; env[s] = g
    def F(t, x):
        try: return fine(('-', *t), {**v, s: x}, unit)
        except (NoValue, ZeroDivisionError): return None
    def bisect(t, a, b, test):
        a, b = mp.mpf(float(a)), mp.mpf(float(b))
        for _ in range(130):
            m = (a + b) / 2
            if test(F(t, m)): a = m
            else: b = m
        return [a, b]
    for gr in line.groups:
        for op, a, b in gr:
            t = (a, b)
            with np.errstate(all='ignore'): y = np.broadcast_to(np.asarray(many(a, env, float(unit)) - many(b, env, float(unit)), float), g.shape)
            ok = np.isfinite(y)
            z = ok & (y == 0)                       # (0 next to 0 is e^x too small for a float, no solution)
            z[0] = z[-1] = False
            z[1:-1] &= (y[:-2] != 0) & (y[2:] != 0)
            out += [mp.mpf(float(x)) for x in g[z][:60]]
            for i in np.nonzero(ok[:-1] & ok[1:] & (y[:-1] * y[1:] < 0))[0][:80]:
                up = y[i] < 0
                try:
                    x = mp.findroot(lambda q: fine(('-', *t), {**v, s: q}, unit), (float(g[i]), float(g[i + 1])), solver='anderson', tol=mp.mpf(10) ** -60, maxsteps=40)
                    if g[i] <= x <= g[i + 1]: out.append(x); continue
                except (NoValue, ValueError, ZeroDivisionError): pass
                out += bisect(t, g[i], g[i + 1], lambda q: q is not None and (q < 0) == up)
            for i in np.nonzero(ok[:-1] != ok[1:])[0][:60]:
                out += bisect(t, *((g[i], g[i + 1]) if ok[i] else (g[i + 1], g[i])), lambda q: q is not None)
            m = np.abs(y)
            with np.errstate(all='ignore'): low = np.nonzero((m[1:-1] > 1e-200) & (m[:-2] != m[1:-1]) & ok[:-2] & ok[1:-1] & ok[2:] & (m[1:-1] <= m[:-2]) & (m[1:-1] <= m[2:]) & (m[1:-1] < 1e-2 * (1 + np.nanmax(np.where(ok, np.minimum(m, 1e6), 0)))))[0]
            for i in low[:60]:
                a_, b_ = mp.mpf(float(g[i])), mp.mpf(float(g[i + 2])); r = (mp.sqrt(5) - 1) / 2       # a touching point
                for _ in range(100):
                    c, d = b_ - r * (b_ - a_), a_ + r * (b_ - a_)
                    p, q = F(t, c), F(t, d)
                    if p is None or q is None: break
                    if abs(p) < abs(q): b_ = d
                    else: a_ = c
                x = (a_ + b_) / 2
                out.append(x)
                for k in range(1, 61):                                                  # (a touching point is only found to half the figures)
                    if abs(x * k - mp.nint(x * k)) < 1e-9: out.append(mp.nint(x * k) / k); break
    def exact(x):                               # 2.99999...: the end of a line's values has to be the number itself
        for k in range(1, 13):
            if abs(x * k - mp.nint(x * k)) < mp.mpf(10) ** -25: return mp.nint(x * k) / k
        return x
    return [exact(x) for x in out]

def rounded(lost, added, line):
    """answers typed as decimals: every lost solution has its rounded self among the added ones"""
    dps = [(mp.mpf(m.group(0)), len(m.group(1))) for m in re.finditer(r'\d*\.(\d+)', line)]
    def pair(a, b): return any(abs(abs(b) - x) < 1e-15 and abs(a - b) <= mp.mpf('0.5000001') * mp.mpf(10) ** -d and abs(b) >= 20 * mp.mpf(10) ** -d for x, d in dps)
    return len(lost) == len(added) and all(any(pair(a, b) for b in added) for a in lost)

def judge(l1, l2, step='0', lo='', hi='', deg=''):
    try: A, B = Line(l1), Line(l2)
    except (Bad, IndexError): return '!'
    step = step or '0'
    unit = 1 if (step != '0' or A.calculus or B.calculus or deg != 'deg') else mp.pi / 180
    rnd = np.random.default_rng(5)
    def body(L):                              # y=f(x): f
        if L.expr: return L.expr
        if len(L.groups) == 1 and len(L.groups[0]) == 1 and L.groups[0][0][0] == '=' and L.groups[0][0][1][0] == 'var' and L.groups[0][0][1][1] not in letters(L.groups[0][0][2]): return L.groups[0][0][2]
    a, b = body(A), body(B)
    if step != '0' or (A.expr and B.expr):
        if a is None or b is None: return '!'
        names = sorted(letters(a) | letters(b))
        indef = has(a, 'integrate') or has(b, 'integrate')
        var = 'x' if 'x' in names or not names else [n for n in names if n not in 'CK'][0] if [n for n in names if n not in 'CK'] else names[0]
        def slope(t, v):                      # d/dx, an integral without limits taken as what is under it
            if t[0] in ('+', '-'): x, y = slope(t[1], v), slope(t[2], v); return x + y if t[0] == '+' else x - y
            if t[0] == 'neg': return -slope(t[1], v)
            if t[0] == 'integrate': return fine(t[1], v, unit)
            if t[0] == '*' and not letters(t[1]) and has(t[2], 'integrate'): return fine(t[1], v, unit) * slope(t[2], v)
            if has(t, 'integrate'): raise Bad('integral')
            return mp.diff(lambda x: fine(t, {**v, var: x}, unit), v[var])
        good = worse = 0
        for i in range(60):
            v = {n: mp.mpf(float(rnd.uniform(0.2, 6) if i % 2 else rnd.uniform(-7, 7))) for n in names + ['x']}
            def at(f):
                try: return f()
                except (NoValue, ZeroDivisionError): return None
            p = at(lambda: slope(a, v) if step == '1' or indef else fine(a, v, unit))
            q = at(lambda: slope(b, v) if step == '2' or indef else fine(b, v, unit))
            if p is None or q is None: worse += p != q; continue
            if abs(p - q) > mp.mpf(10) ** -12 * (1 + abs(p)):
                if not names and rounded([p], [q], l2): return 'Y'
                return 'N'
            good += 1
        if good < 5: return '?'
        if (step == '2' or (has(a, 'integrate') and not has(b, 'integrate'))) and not (letters(b) - letters(a) - {var}): return 'N'
        return 'Y'
    if A.expr or B.expr: return '!'
    names = sorted(A.has | B.has)
    if not names: return '?'
    answers = all(len(g) == 1 and g[0][0] == '=' and g[0][1][0] == 'var' and not letters(g[0][2]) for g in B.groups)
    eq = all(r[0] == '=' for L in (A, B) for g in L.groups for r in g)
    rng = (None, None)
    if lo and hi: rng = tuple(float(fine(Reader(x).sum(), {}, unit)) for x in (lo, hi))
    lost = added = both = 0
    system = len(names) > 1 and (len(A.groups[0]) > 1)
    if system:                                # the point of line 2 in line 1, and what line 1 gives (linear here)
        v = {g[1][1]: fine(g[2], {}, unit) for g in B.groups[0] if g[1][0] == 'var' and not letters(g[2])}
        if set(v) != set(names): return '?'
        return 'Y' if true_at(A, v, unit) else 'N'
    for turn in range(1 if len(names) == 1 else 7):
        for s in names if len(names) < 5 else names[:4]:
            pick = [mp.mpf(int(q)) / 2 for q in rnd.choice([1, 2, 3, 5, 7, 9, 11, 13, 4, 6], len(names), replace=False)]
            v = {n: (x if turn < 4 else x * (1 if rnd.random() < .5 else -1)) for n, x in zip(names, pick)}
            r = rng
            if (A.trig or B.trig) and r[0] is None: r = (0., 360. if unit != 1 else float(2 * mp.pi))
            ps = sorted(set(places(A, s, v, unit, *r) + places(B, s, v, unit, *r)))
            if r[0] is not None: ps = [mp.mpf(r[0])] + [p for p in ps if r[0] <= p <= r[1]] + [mp.mpf(r[1])]
            if not eq:                        # and between them
                ps = sorted(ps + [(p + q) / 2 for p, q in zip(ps, ps[1:])] + ([ps[0] - 1, ps[-1] + 1] if ps and r[0] is None else []))
            L, D, S = [], [], 0
            for p in ps:
                x, y = true_at(A, {**v, s: p}, unit), true_at(B, {**v, s: p}, unit)
                S += x and y
                def add(l):
                    if not l or abs(l[-1] - p) > mp.mpf(10) ** -14 * (1 + abs(p)): l.append(p)
                # a place found to 38 figures only: the exact one is beside it
                near = lambda l: any(true_at(l, {**v, s: p + d}, unit, True) for d in (mp.mpf(10) ** -30 * (1 + abs(p)), -mp.mpf(10) ** -30 * (1 + abs(p))))
                if x and not y and not (eq and near(B)): add(L)
                if y and not x and not (eq and near(A)): add(D)
            if L and D and eq and rounded(L, D, l2): L, D, S = [], [], S + 1
            if len(names) > 1 and L and s not in B.has and all(abs(x) < 1e-20 for x in L): continue      # divided by a letter, taken as not 0
            if len(names) > 1 and L and turn >= 4: continue
            lost += len(L); added += len(D); both += S
    if lost: return 'N'
    if added: return 'N' if answers or not eq or not both else 'A'
    return 'Y' if both else '?'

if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor
    def one(p):
        try: return judge(*p)
        except Exception as e: return '! ' + repr(e)[:80]
    if '--judge' in sys.argv: rows = [l.rstrip('\n').split('|') for l in sys.stdin]; want = None
    else:
        rows, want = [], []
        for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'v210check_pairs.txt')):
            if l.strip() and l[0] != '#': p = l.rstrip('\n').split('|'); want.append(p[0]); rows.append(p[1:7])
    with ProcessPoolExecutor(min(12, os.cpu_count() or 2)) as ex: got = list(ex.map(one, rows, chunksize=4))
    if want is None: print('\n'.join(got)); sys.exit()
    wrong = 0
    for w, g, r in zip(want, got, rows):
        if w != g: wrong += 1; print(f'{w} is written, {g} comes out: {"|".join(r)}')
    print(f'v210check_truth: {len(rows) - wrong} of {len(rows)} verdicts of the file come out the same')
    sys.exit(wrong != 0)
