"""The answers of Practise's maths questions, from their words alone: each way's words as a pattern, and SymPy or a textbook formula on what stands
in them. Nothing here comes from cgos/src. right(q): the numbers, or the function, that q's answer has to be."""
import re
import sympy as sp
from sympy.parsing.sympy_parser import parse_expr, standard_transformations, implicit_multiplication_application
x, y, t, n, r, k, z, w, theta = sp.symbols('x y t n r k z w theta')
def E(s):
    """the calculator's text as SymPy: ((a)/(b)), ^( ), 2xsin(3x), ~3"""
    s = s.replace('~', '-').lower()
    s = re.sub(r'(sin|cos|tan|ln|sqrt)\(', r' \1(', s)
    s = re.sub(r'(?<![a-z])(xy|zw)(?![a-z])', lambda m: '*'.join(m[1]), s)
    s = re.sub(r'(?<![a-z])([xytn])(?=e\^)', r'\1*', s)
    s = re.sub(r'(?<![a-z])([xytnrkc])\(', r'\1*(', s)
    s = re.sub(r'\)(pi|i)\b', r')*\1', s)
    return parse_expr(s.replace('^', '**'), {'x': x, 'y': y, 't': t, 'n': n, 'r': r, 'k': k, 'z': z, 'w': w, 'theta': theta, 'c': sp.Symbol('c'), 'i': sp.I, 'e': sp.E, 'pi': sp.pi, 'ln': sp.log, 'sin': sp.sin, 'cos': sp.cos, 'tan': sp.tan, 'sqrt': sp.sqrt},
                      standard_transformations + (implicit_multiplication_application,))
def eq(s): a, b = s.split('='); return E(a) - E(b)
F = float
deg = sp.pi / 180
def around(f, lo=0, hi=360):            # the angles of a circle where f is 0, by its signs
    g, out, step = sp.lambdify(x, f.subs(x, x * deg), 'math'), [], .37
    a = lo + 1e-4
    while a < hi:
        b = min(a + step, hi)
        if g(a) * g(b) < 0 and abs(g(a)) < 5 and abs(g(b)) < 5:
            p, q = a, b
            for _ in range(60):
                m = (p + q) / 2
                if g(p) * g(m) <= 0: q = m
                else: p = m
            out.append(p)
        a = b
    return out
def slope(curve, a, b): return (-sp.diff(curve, x) / sp.diff(curve, y)).subs({x: a, y: b})
def side(a, b, C): return sp.sqrt(a * a + b * b - 2 * a * b * sp.cos(C * deg))
def acos(c): return sp.acos(c) / deg
def phi(v): return sp.erfc(-v / sp.sqrt(2)) / 2
def quantile(p):
    a, b = -9., 9.
    for _ in range(80): a, b = ((a + b) / 2, b) if F(phi((a + b) / 2)) < p else (a, (a + b) / 2)
    return a
def bin_(N, p, k): return sp.binomial(N, k) * p ** k * (1 - p) ** (N - k)
def coefficient(f, k): return sp.diff(f, x, k).subs(x, 0) / sp.factorial(k)
def series(f, k): return sum(coefficient(f, j) * x ** j for j in range(k + 1))
def vec(s): return sp.Matrix([E(c) for c in s.split(',')])
def hit(m, M, u, v, e): return (m * u + M * v + e * m * (u - v)) / (m + M)          # both conservation of momentum and e (u - v) = vB - vA
N = r'(-?[\d.]+)'
D = '°'
SF = r', to 3 significant figures\.'
R = sp.Rational
def num(s): return R(s)
# (words, # a number; the answer from their groups; how a group is read)
WAYS = [
    (r'Find the least value of \$(.*)\$\.', lambda f: [f.subs(x, sp.solve(sp.diff(f, x), x)[0])], E),
    (r'The curve \$y=(.*)\$ has two stationary points\. Find both values of x\.', lambda f: sp.solve(sp.diff(f, x), x), E),
    (r'Find the gradient of \$y=(.*)\$ where \$x=(.*)\$\.', lambda f, a: [sp.diff(f, x).subs(x, a)], E),
    (r'Find the tangent to \$y=(.*)\$ at the point where \$x=(.*)\$\.', lambda f, a: sp.expand(f.subs(x, a) + sp.diff(f, x).subs(x, a) * (x - a)), E),
    (r'Find the exact area between \$y=(.*)\$, the x-axis and the lines \$x=(.*)\$ and \$x=(.*)\$\.', lambda f, a, b: [sp.integrate(f, (x, a, b))], E),
    (r'The curve \$y=(.*)\$ and the x-axis enclose a region\. Find its exact area\.', lambda f: [abs(sp.integrate(f, (x, *sorted(sp.solve(f, x)))))], E),
    (r'Find the exact area under \$y=(.*)\$ between \$x=(.*)\$ and \$x=(.*)\$\.', lambda f, a, b: [sp.integrate(sp.expand(f), (x, a, b))], E),
    (r'Integrate \$(.*)\$ with respect to x\.', lambda f: f, E),
    (r'Find the gradient of the curve \$(.*)\$ at the point \$\((.*),(.*)\)\$\.', lambda c, a, b: [slope(eq(c), E(a), E(b))] if eq(c).subs({x: E(a), y: E(b)}) == 0 else None, str),
    (r'A curve has \$x=(.*)\$ and \$y=(.*)\$\. Find its gradient where \$t=(.*)\$\.', lambda X, Y, a: [(sp.diff(Y, t) / sp.diff(X, t)).subs(t, a)], E),
    (r'A curve has \$x=(.*)\$ and \$y=(.*)\$\. Find dy/dx in terms of t\.', lambda X, Y: sp.diff(Y, t) / sp.diff(X, t), E),
    (r'Solve \$(.*)\$ for x from 0° to 360°\. Give 3 significant figures\.', lambda s: around(eq(s)), str),
    (r'\$(.*)sin\(x\)\+(.*)cos\(x\)\$ is written as R sin\(x\+α\) with R above 0\. Find R exactly\.', lambda a, b: [sp.sqrt(a * a + b * b)], num),
    (r'\$(.*)sin\(x\)\+(.*)cos\(x\)\$ is written as R sin\(x\+α\) with α acute\. Find α in degrees' + SF, lambda a, b: [sp.atan2(b, a) / deg], num),
    (r'In triangle ABC, a = # cm, b = # cm and C = #°\. Find c to 3 significant figures\.', lambda a, b, C: [side(a, b, C)], num),
    (r'In triangle ABC, a = # cm, b = # cm and c = # cm\. Find A to 3 significant figures\.', lambda a, b, c: [acos((b * b + c * c - a * a) / (2 * b * c))], num),
    (r'In triangle ABC, c = # cm, A = #° and B = #°\. Find a to 3 significant figures\.', lambda c, A, B: [c * sp.sin(A * deg) / sp.sin((180 - A - B) * deg)], num),
    (r'A sector has radius # cm and angle # radians\. Find its area\.', lambda a, b: [a * a * b / 2], num),
    (r'An arc of a circle with radius # cm is # cm long\. Find its angle in radians' + SF, lambda a, l: [l / a], num),
    (r'A sector has radius # cm and angle # radians\. Find the area between its arc and its chord' + SF, lambda a, b: [a * a * (b - sp.sin(b)) / 2], num),
    (r'Find the centre of the circle \$(.*)\$\.', lambda c: [sp.solve(sp.diff(eq(c), v), v)[0] for v in (x, y)], str),
    (r'Find the radius of the circle \$(.*)\$\.', lambda c: [sp.sqrt(-eq(c).subs({v: sp.solve(sp.diff(eq(c), v), v)[0] for v in (x, y)}))], str),
    (r'\$(.*)\$ has equal roots\. Find (?:both values of )?k\.', lambda c: sp.solve(sp.discriminant(eq(c.replace('kx', 'k*x').replace('Kx', 'k*x')), x), k), str),
    (r'\$(.*)\$ is a factor of \$(.*)\$\. Factorise it fully\.', lambda f, g: g if sp.rem(g, f, x) == 0 else None, E),
    (r'Write \$(.*)\$ in partial fractions\.', lambda f: f, E),
    (r'Expand \$(.*)\$ in ascending powers of x, up to the term in \$x\^\((.*)\)\$\.', series, E),
    (r'Find the coefficient of \$x\^\((.*)\)\$ in the expansion of \$(.*)\$\.', lambda k, f: [sp.Poly(sp.expand(f), x).coeff_monomial(x ** k)], E),
    (r'Solve \$(.*)\$\. Give (?:the exact answer|3 significant figures)\.', lambda s: [v for v in sp.solve(eq(s), x) if v.is_real and not sp.N(eq(s).subs(x, v + sp.Float('1e-9'))).has(sp.I)], str),
    (r'The sum of the first n terms of an arithmetic series is \$(.*)\$\. Find its common difference\.', lambda f: [f.subs(n, 2) - 2 * f.subs(n, 1)], E),
    (r'The sum of the first n terms of an arithmetic series is \$(.*)\$\. Find its nth term\.', lambda f: sp.expand(f - f.subs(n, n - 1)), E),
    (r'Newton-Raphson for \$(.*)=0\$ starts at \$x=(.*)\$\. Find the next value' + SF, lambda f, a: [a - f.subs(x, a) / sp.diff(f, x).subs(x, a)], E),
    (r'An iteration starts at \$x=(.*)\$\. From each x the next one is \$(.*)\$\. Do it twice' + SF, lambda a, f: [f.subs(x, f.subs(x, a))], E),
    (r'X is Normal with mean # and standard deviation #\. Find the probability that X is below #' + SF, lambda m, s, v: [phi((v - m) / s)], num),
    (r'X is Normal with mean # and standard deviation #\. X is below x with probability #\. Find x to 3 significant figures\.', lambda m, s, p: [m + s * quantile(F(p))], num),
    (r'X is binomial with n = # and p = #\. Find P\(X = #\) to 3 significant figures\.', lambda a, p, b: [bin_(a, p, b)], num),
    (r'X is binomial with n = # and p = #\. Find P\(X≤#\) to 3 significant figures\.', lambda a, p, b: [sum(bin_(a, p, j) for j in range(b + 1))], num),
    (r'P\(A\) = #, P\(B\) = # and P\(A and B\) = #\. Find P\(A or B\)\.', lambda a, b, c: [a + b - c] if c <= min(a, b) and a + b - c <= 1 else None, num),
    (r'P\(A\) = #, P\(B\) = # and P\(A and B\) = #\. Find P\(A given B\) to 3 significant figures\.', lambda a, b, c: [c / b] if c <= min(a, b) and a + b - c <= 1 else None, num),
    (r'A car moving at # m/s speeds up at # m/s² for # s\. Find its speed then\.', lambda u, a, T: [u + a * T], num),
    (r'A car moving at # m/s speeds up at # m/s² for # s\. Find how far it goes in that time\.', lambda u, a, T: [sp.integrate(u + a * t, (t, 0, T))], num),
    (r'A car moving at # m/s speeds up steadily and goes # m in # s\. Find its acceleration\.', lambda u, s, T: [2 * (s - u * T) / T ** 2], num),
    (r'A particle on a line is \$(.*)\$ metres from O after t seconds\. Find its velocity when \$t=(.*)\$\.', lambda s, a: [sp.diff(s, t).subs(t, a)], E),
    (r'A particle on a line is \$(.*)\$ metres from O after t seconds\. Find its acceleration when \$t=(.*)\$\.', lambda s, a: [sp.diff(s, t, 2).subs(t, a)], E),
    (r'A particle starts at O\. Its velocity after t seconds is \$(.*)\$ m/s\. Find its displacement from O when \$t=(.*)\$\.', lambda v, a: [sp.integrate(v, (t, 0, a))], E),
    (r'A ball is kicked from level ground at # m/s, #° above the horizontal\. Find its greatest height, with g = 9\.8 m/s²' + SF, lambda u, a: [(u * sp.sin(a * deg)) ** 2 / (2 * R('9.8'))], num),
    (r'A ball is kicked from level ground at # m/s, #° above the horizontal\. Find how far away it lands, with g = 9\.8 m/s²' + SF, lambda u, a: [2 * u * sp.sin(a * deg) * u * sp.cos(a * deg) / R('9.8')], num),
    (r'Forces of \(#, #\) N and \(#, #\) N act on a mass of # kg\. Find the size of its acceleration' + SF, lambda a, b, c, d, m: [sp.sqrt((a + c) ** 2 + (b + d) ** 2) / m], num),
    (r'\$z=(.*)\$ and \$w=(.*)\$\. Find \$zw\$\.', lambda a, b: [sp.expand(a * b)], E),
    (r'\$z=(.*)\$\. Find the modulus of z exactly\.', lambda a: [sp.Abs(a)], E),
    (r'\$z=(.*)\$ and \$w=(.*)\$\. Find \$\(\(z\)/\(w\)\)\$ in the form a\+bi\.', lambda a, b: [sp.simplify(a / b)], E),
    (r'The rows of a matrix are \((.*)\) and \((.*)\)\. Find its determinant\.', lambda a, b: [sp.Matrix([a.T, b.T]).det()], vec),
    (r'The rows of a matrix are \((.*)\) and \((.*)\)\. Find both eigenvalues\.', lambda a, b: list(sp.Matrix([a.T, b.T]).eigenvals()), vec),
    (r'The roots of \$(.*)\$ are α, β and γ\. Find α²\+β²\+γ²\.', lambda c: [sp.re(sum(v ** 2 for v in sp.Poly(eq(c), x).nroots(n=30)))], str),
    (r'Find the sum of \$(.*)\$ for r from 1 to #\.', lambda f, m: [sum(E(f).subs(r, j) for j in range(1, int(m) + 1))], str),
    (r'Find the Maclaurin series of \$(.*)\$ up to the term in \$x\^\((.*)\)\$\.', series, E),
    (r'Find the exact area inside the polar curve \$r=(.*)\$\.', lambda f: [sp.integrate(sp.expand(f ** 2) / 2, (theta, 0, 2 * sp.pi))], E),
    (r'Find the vector product of \((.*)\) and \((.*)\)\.', lambda a, b: list(a.cross(b)), vec),
    (r'A \(# kg, # m/s\) hits B \(# kg, # m/s, the same way\) on a line\. e = #\. Find the velocity of B after it' + SF, lambda m, u, M, v, e: [hit(m, M, u, v, e)] if u > v else None, num),
    (r'X is Poisson with mean #\. Find P\(X = #\) to 3 significant figures\.', lambda m, a: [sp.exp(-m) * m ** a / sp.factorial(a)], num),
]
WAYS = [(re.compile(w.replace('#', N)), f, how) for w, f, how in WAYS]
def which(q):
    """the row of WAYS its words are, None: none or two"""
    ask = q.ask.replace('$Y', '$y').replace('$T', '$t').replace('$Z', '$z').replace('$W', '$w').replace('((Z)/(W))', '((z)/(w))').replace('$zW', '$zw')
    l = [(i, m) for i, m in ((i, w.fullmatch(ask)) for i, (w, _, _) in enumerate(WAYS)) if m]
    return l[0] if len(l) == 1 else None
def split(s):
    """at the commas outside brackets"""
    out, d = [''], 0
    for c in s:
        d += (c == '(') - (c == ')')
        if c == ',' and not d: out.append('')
        else: out[-1] += c
    return out
AT = [sp.Rational(3, 10), sp.Rational(11, 7), sp.Rational(-2, 9)]
def same(f, g): return all(abs(complex(sp.N((f - g).subs({v: a for v in (x, t, n)})))) < 1e-9 for a in AT)
def terms(e): return len(sp.Add.make_args(e))
def wrong(q, text):
    """what is wrong with text as q's answer, None: nothing"""
    w = which(q)
    if not w: return 'its words are no pattern here (or two)'
    _, f, how = WAYS[w[0]]
    right = f(*map(how, w[1].groups()))
    if right is None: return 'the question makes no sense'
    if q.how in 'fpks+':
        e = E(text)
        if q.how == '+': return None if same(sp.diff(e, x), right) else ('derivative', right)
        if not same(e, right): return ('should be', right)
        if q.how == 'p' and sp.expand(e) != e: return 'not multiplied out'
        if q.how == 'k' and len(sp.factor_list(right)[1]) != text.count('('): return 'not all its factors'
        if q.how == 's' and terms(e) != len(sp.factor_list(sp.fraction(sp.together(right))[1])[1]): return 'not split'
        return None
    got, right = [complex(sp.N(E(v))) for v in split(text)], [complex(sp.N(v)) for v in right]
    if q.how != 'o': got, right = (sorted(l, key=lambda c: (c.real, c.imag)) for l in (got, right))
    if len(got) != len(right): return ('should be', right)
    return None if all(abs(a - b) < 1e-7 * (1 + abs(b)) for a, b in zip(got, right)) else ('should be', right)
