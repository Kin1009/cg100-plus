#!/usr/bin/env python3
"""Writes detest_expected.txt: Slope Field's cases (detest.c) worked out by SciPy, not by our own code (needs scipy; the
suite itself does not). DOP853 at 1e-12, Radau for the stiff ones; equilibrium points from numpy's eigenvalues at points
found by hand; the methods' tables written out in Fractions.
    python3 cgos/tests/detest_ref.py > cgos/tests/detest_expected.txt"""
from fractions import Fraction as Fr
from math import *
import numpy as np
from scipy.integrate import solve_ivp
A, B, C, E = 1, 2, 3, 5                       # detest.c: A = 1, B = 2 ...
def ref(f, t0, y0, ts, stiff=False):
    out = []
    for t in ts:
        r = solve_ivp(lambda t, y: f(t, *y), (t0, t), y0, method='Radau' if stiff else 'DOP853', rtol=1e-12 if not stiff else 1e-10, atol=1e-13)
        assert r.success
        out.append(' '.join('%.10g' % v for v in r.y[:, -1]))
    return out
def solve(kind, src, f, t0, y0, end, ts, stop='end', at=None, stiff=False, tol=1e-6):
    """stop: how the curve ends; at: where"""
    v = ref(f, t0, y0, ts, stiff)
    print('solve %d|%s|%r|%s|%r|%r|%s\t%s %s %g\t%s' % (kind, src, t0, ';'.join(map(repr, y0)), end, abs(end - t0) or 1, ';'.join(map(repr, ts)), stop, end if at is None else repr(at), tol, '|'.join(v)))
# exact solutions are beside them where there is one: checked here too
def close(a, b): assert abs(a - b) <= 1e-9 * (1 + abs(b)), (a, b)
close(float(ref(lambda x, y: [x - y], 0, [1], [2])[0]), 2 * exp(-2) + 1)
close(float(ref(lambda x, y: [y * (1 - y / 5)], 0, [.5], [2])[0]), 5 / (1 + 9 * exp(-2)))
solve(0, '(x)/(Y)', lambda x, y: [x / y], 0, [2], 6.3, [1, 3, 6.3])
solve(0, 'x-Y', lambda x, y: [x - y], 0, [1], 6.3, [.5, 2, 6])
solve(0, 'x-Y', lambda x, y: [x - y], 0, [1], -6.3, [-2, -6])
solve(0, 'e^(-x^(2))+Y*sin(x)', lambda x, y: [exp(-x * x) + y * sin(x)], 0, [0], 6.3, [2, 6])
solve(0, 'A*Y*(1-(Y)/(E))', lambda x, y: [y * (1 - y / 5)], 0, [.5], 6.3, [2, 6])
solve(0, 'cos(x)*ln(Y+2)', lambda x, y: [cos(x) * log(y + 2)], 1, [1], 8, [4, 8])
solve(0, 'sqrt(x)+Y^(2)', lambda x, y: [sqrt(x) + y * y], 1, [-3], 1.5, [1.2, 1.5])
solve(0, '(Y)^((1)/(3))', lambda x, y: [copysign(abs(y) ** (1 / 3), y)], 0, [-1], 5, [2, 5])
solve(0, '5Y', lambda x, y: [5 * y], 0, [1], 40, [10, 40], tol=1e-5)
# poles: y = 1/(1-x), y = tan(x+pi/4), y = 2/(x-2), sqrt(1-x^2), ln|x-1|, (1-x/2)^2
solve(0, 'Y^(2)', lambda x, y: [y * y], 0, [1], 6.3, [.5, .9, .99], 'pole', 1.0)
solve(0, 'Y^(2)', lambda x, y: [y * y], 0, [-1], -6.3, [-.5, -.9], 'pole', -1.0)
solve(0, '1+Y^(2)', lambda x, y: [1 + y * y], 0, [1], 6.3, [.5], 'pole', pi / 4)
solve(0, 'x*Y^(3)', lambda x, y: [x * y ** 3], 0, [1], 6.3, [.5, .9], 'pole', 1.0)
solve(0, '-(Y)/(x)', lambda x, y: [-y / x], 1, [1], -6.3, [.5, .1], 'pole', 0.0)
solve(0, '-(x)/(Y)', lambda x, y: [-x / y], 0, [1], 6.3, [.5, .99], 'steep', 1.0)
solve(0, '(1)/(x-1)', lambda x, y: [1 / (x - 1)], 0, [0], 6.3, [.5, .9], 'steep', 1.0)
solve(0, 'tan(x)', lambda x, y: [tan(x)], 0, [0], 6.3, [1, 1.5], 'steep', pi / 2)
solve(0, '-sqrt(Y)', lambda x, y: [-sqrt(max(y, 0))], 0, [1], 6, [1, 1.9], 'none', 2.0)
# stiff: one it can do, one it says it can't
solve(0, '-1000*(Y-cos(x))', lambda x, y: [-1000 * (y - cos(x))], 0, [0], 3, [1, 2.5], stiff=True)
print('solve 0|-100000*Y|0|1|6|6|5\tstiff\t')
print('solve 0|-1000000*(Y-cos(x))|0|3|-6.3|12.6|-5\tbig\t')
print('solve 0|ln(-1-x^(2))|0|1|6|6|5\tnone\t')
solve(1, '-Y-0.2D+cos(x)', lambda x, y, d: [d, -y - .2 * d + cos(x)], 0, [1, 0], 20, [5, 20])
solve(1, '5*(1-Y^(2))*D-Y', lambda x, y, d: [d, 5 * (1 - y * y) * d - y], 0, [2, 0], 20, [5, 20], tol=1e-5)
solve(1, '-sin(Y)', lambda x, y, d: [d, -sin(y)], 0, [3, 0], 20, [5, 20], tol=2e-5)      # (it starts near the top: a small error grows 100 times)
solve(2, 'x-0.5x*Y;-0.75Y+0.25x*Y', lambda t, x, y: [x - .5 * x * y, -.75 * y + .25 * x * y], 0, [2, 1], 20, [5, 20])
solve(2, 'Y+T;-x', lambda t, x, y: [y + t, -x], 0, [1, 0], 10, [3, 10])
solve(3, '-0.5x*Y;0.5x*Y-0.1Y;0.1Y', lambda t, x, y, z: [-.5 * x * y, .5 * x * y - .1 * y, .1 * y], 0, [.99, .01, 0], 60, [10, 60])
solve(3, '10(Y-x);x(28-Z)-Y;x*Y-(8)/(3)*Z', lambda t, x, y, z: [10 * (y - x), x * (28 - z) - y, x * y - 8 / 3 * z], 0, [1, 1, 1], 5, [1, 5], tol=1e-4)
def kind(J):
    l = np.linalg.eigvals(np.array(J, float))
    a, b = sorted(l.real)
    if abs(l[0].imag) > 1e-9: return 'Centre' if abs(a) < 1e-9 else 'Stable Spiral' if a < 0 else 'Unstable Spiral'
    if min(abs(a), abs(b)) < 1e-9: return 'Not Decided'
    return 'Saddle Point' if a * b < 0 else 'Stable Node' if b < 0 else 'Unstable Node'
def points(k, src, win, pts, J):
    print('points %d|%s|%s\t%s' % (k, src, ';'.join(map(repr, win)), '|'.join(sorted('%.8g %.8g %s' % (x + 0., y + 0., kind(J(x, y))) for x, y in pts))))
points(2, 'x-0.5x*Y;-0.75Y+0.25x*Y', [-1, 8, -1, 6], [(0, 0), (3, 2)], lambda x, y: [[1 - .5 * y, -.5 * x], [.25 * y, -.75 + .25 * x]])
points(2, 'x*(3-x-2Y);Y*(2-x-Y)', [-1, 5, -1, 5], [(0, 0), (1, 1), (3, 0), (0, 2)], lambda x, y: [[3 - 2 * x - 2 * y, -2 * x], [-y, 2 - x - 2 * y]])
points(1, '-sin(Y)-0.2D', [-7, 7, -3, 3], [(k * pi, 0) for k in range(-2, 3)], lambda y, d: [[0, 1], [-cos(y), -.2]])
points(1, '-Y', [-7, 7, -3, 3], [(0, 0)], lambda y, d: [[0, 1], [-1, 0]])
points(1, '-2D-Y', [-7, 7, -3, 3], [(0, 0)], lambda y, d: [[0, 1], [-1, -2]])
points(2, 'x+Y;4x-2Y', [-5, 5, -5, 5], [(0, 0)], lambda x, y: [[1, 1], [4, -2]])
points(2, 'x+3Y;-3x+Y', [-5, 5, -5, 5], [(0, 0)], lambda x, y: [[1, 3], [-3, 1]])
points(2, '2x+Y;x+2Y', [-5, 5, -5, 5], [(0, 0)], lambda x, y: [[2, 1], [1, 2]])
points(2, '1+x^(2);Y', [-5, 5, -5, 5], [], None)
points(2, 'x^(2);Y', [-5, 5, -5, 5], [(0, 0)], lambda x, y: [[2 * x, 0], [0, 1]])
def table(m, src, f, x, y, h, n):
    x, y, h = map(Fr, (x, y, h))
    out, s, was = [], (m, src, float(x), float(y), float(h), n), None
    for _ in range(n):
        k1 = f(x, y)
        if m == 0: y += h * k1
        elif m == 1: y += h * (k1 + f(x + h, y + h * k1)) / 2
        elif m == 2: was, y = y, (y + h * k1 if was is None else was + 2 * h * k1)
        else:
            k2 = f(x + h / 2, y + h / 2 * k1); k3 = f(x + h / 2, y + h / 2 * k2); k4 = f(x + h, y + h * k3)
            y += h * (k1 + 2 * k2 + 2 * k3 + k4) / 6
        x += h
        out.append('%.11g' % y)
    print('table %d|%s|%r|%r|%r|%d\t%s' % (*s, ' '.join(out)))
for m in range(4):
    table(m, 'x+Y', lambda x, y: x + y, 0, 1, '0.1', 5)
    table(m, '(x^(2)-Y)/(x+Y)', lambda x, y: (x * x - y) / (x + y), 1, 2, '0.25', 4)
# y'' = f: y+ = 2y - y- + h^2 f, dy/dx = (y+ - y-) / 2h; f = p(x, y) + q(x, y) dy/dx, so the next value is found exactly
def second(src, p, q, x, y, d, h, n):
    x, y, d, h = map(Fr, (x, y, d, h))
    s = (src, float(x), float(y), float(d), float(h), n)
    v = [y, y + h * d + h * h / 2 * (p(x, y) + q(x, y) * d)]
    while len(v) <= n:
        x += h
        a, b = v[-2:]
        P, Q = p(x, b), q(x, b)
        v.append((2 * b - a + h * h * P - h * Q * a / 2) / (1 - h * Q / 2))
    print('table 4|%s|%r|%r;%r|%r|%d\t%s' % (*s, ' '.join('%.11g' % t for t in v[1:])))
second('x+Y', lambda x, y: x + y, lambda x, y: 0, 0, 1, 2, '0.1', 5)
second('x^(2)-3Y-2x*D', lambda x, y: x * x - 3 * y, lambda x, y: -2 * x, 1, 2, -1, '0.2', 5)
second('Y*D-2', lambda x, y: Fr(-2), lambda x, y: y, 0, 1, 1, '0.1', 4)
