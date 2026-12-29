#!/usr/bin/env python3
"""Units in Calculate (src/unit.c, units.c).
  1 every unit's factor against v210units_ref/factors.txt (scipy.constants, pint: not the calculator's own numbers), and + off against the
    OS's own seven-figure factors (v210units_ref/casio.txt: measured on OS 02.20, one of every unit of its Catalog)
  2 random sums of quantities, worked out here a second time with the powers of m, kg, s, A, K, mol: value, unit and refusals
  3 written cases: which unit an answer gets, exact answers, temperatures, words, letters and Ans
  4 exam questions by keys from HOME, FORMAT, the lists, what is kept over a restart; variables named m, g, N stay variables
Prints 'passed N of M'."""
import os, random, re, subprocess, sys
import scratch
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.environ.get('SIM', os.path.join(HERE, '../sim/build/sim'))
ENV = {k: v for k, v in os.environ.items() if k not in ('SIM_VANILLA', 'SIM_LOWER')}
ok = n = 0


def check(what, good, more=''):
    global ok, n
    n += 1; ok += bool(good)
    if not good: print('FAIL', what, more)


RAW = [('angstrom', b'\xe5\x06'), ('H2O', b'H\xe5\xd2O'), ('_th', b'\xe7t\xe7h'), ('_IT', b'\xe7I\xe7T'), ('_15', b'\xe5\xd1\xe5\xd5'), ('ft.lbf', b'ft\xe6\xaalbf'), ('kW.h', b'kW\xe6\xaah'), ('kgf.m', b'kgf\xe6\xaam')]
def raw(s):
    b = s.encode('latin1')
    for a, c in RAW: b = b.replace(a.encode(), c)
    return b


def units(lines, vanilla=False):
    """[(answer or error, reason, note, number)] of the lines, one after another in one Calculate"""
    out = []
    env = dict(ENV, **({'SIM_VANILLA': '1'} if vanilla else {}))
    for i in range(0, len(lines), 200):
        p = subprocess.run([SIM, '--units'] + [raw(l) for l in lines[i:i + 200]], env=env, capture_output=True, timeout=60)
        for l in p.stdout.decode('latin1').rstrip('\n').split('\n'):
            f = l.split('\t')
            out.append((f[1], f[2], f[3], float(f[4])))
    assert len(out) == len(lines), (len(out), len(lines), p.stderr[-300:])
    return out


# 1 ---- the factors
REF = {}
for l in open(HERE + '/v210units_ref/factors.txt'):
    if l[0] != '#': a = l.rstrip('\n').split('\t'); REF[a[0]] = (float(a[1]), tuple(map(int, a[2].split())))
SI = {(1, 0, 0, 0, 0, 0): '[m]', (0, 1, 0, 0, 0, 0): '[kg]', (0, 0, 1, 0, 0, 0): '[s]'}
def si(d): return ''.join('[%s]%s' % (b, '' if e == 1 else '^' + str(e).replace('-', '~')) for b, e in zip(('m', 'kg', 's', 'A', 'K', 'mol'), d) if e)
names = [u for u in REF if u not in ('degC', 'degF')]
# sidereal and tropical years are given for an epoch; mmHg: the conventional one (133.322387415), scipy has the torr
near = {'s-yr': 2e-8, 't-yr': 2e-8, 'mmHg': 2e-7}
for u, r in zip(names, units(['1[%s]>%s' % (u, si(REF[u][1])) for u in names])):
    check('1 ' + u, not r[1] and abs(r[3] / REF[u][0] - 1) < near.get(u, 1e-9), r)
CAS = [l.rstrip('\n').split('\t') for l in open(HERE + '/v210units_ref/casio.txt') if l[0] != '#']
for (u, b, v), r in zip(CAS, units(['1[%s]>[%s]' % (u, b) for u, b, v in CAS], True)):
    check('+ off: 1 ' + u, abs(r[3] - float(v)) <= 5e-10 * abs(float(v)), (r, v))

# 2 ---- random sums
def number(t):
    m = re.match(r'\((-?\d+)\)/\((\d+)\)', t)
    if m: return int(m[1]) / int(m[2]), t[m.end():]
    m = re.match(r'(-?[\d.]+)(?:e(-?)([\d^]+))?', t)
    return float(m[1]) * 10 ** int((m[2] or '') + (m[3] or '0').replace('^', '')), t[m.end():]


PRE = {'k': 1e3, 'm': 1e-3, 'u-': 1e-6, 'M': 1e6, 'G': 1e9, 'n': 1e-9, 'p': 1e-12, 'c': 1e-2, 'd': 1e-1, 'f': 1e-15, 'h': 1e2, 'T': 1e12, 'P': 1e15}
def unit(u):
    if u in REF: return REF[u]
    for p in ('u-',) + tuple(PRE):
        if u.startswith(p) and u[len(p):] in REF: return PRE[p] * REF[u[len(p):]][0], REF[u[len(p):]][1]
    raise KeyError(u)


def read(t):
    """an answer in SI units, and its powers"""
    v, rest = number(t)
    d = [0] * 6
    for u, e in re.findall(r'\[([^]]*)\](?:\^?\(?(-?\d+)\)?)?', rest):
        f, x = unit(u); e = int(e or 1)
        v *= f ** e; d = [a + b * e for a, b in zip(d, x)]
    return v, tuple(d)


rnd = random.Random(210)
POOL = ['m', 'km', 'cm', 'mm', 'ft', 'mile', 'kg', 'g', 'mg', 'lb', 's', 'min', 'h', 'ms', 'A', 'mA', 'K', 'mol', 'N', 'kN', 'J', 'kJ', 'MeV', 'W', 'kW', 'Pa', 'kPa', 'atm', 'bar', 'V', 'mV', 'ohm', 'kohm',
        'C', 'u-C', 'F', 'u-F', 'T', 'Wb', 'H', 'm/s', 'km/h', 'm/s^2', 'cm^2', 'm^2', 'cm^3', 'dm^3', 'L', 'g/mol', 'mol/dm^3', 'J/(kg K)', 'J/(mol K)', 'N/m', 'V/m', 'g/cm^3', 'kW h', 'Hz', 'u-m', 'nm', 'pc', 'eV']
def value(): return rnd.choice(['%d' % rnd.randint(1, 60), '%.2f' % rnd.uniform(.1, 40), '%.1f' % rnd.uniform(1, 500)])
def quantity(dim=None):
    u = rnd.choice(POOL if dim is None else [p for p in POOL if unit(p)[1] == dim])
    v = value()
    return '%s[%s]' % (v, u), float(v) * unit(u)[0], unit(u)[1]
def expression(depth):
    """text, value, powers (None: must be refused)"""
    if not depth: return quantity()
    a, x, d = expression(depth - 1)
    k = rnd.random()
    if k < .3:
        if d in {unit(p)[1] for p in POOL}:
            b, y, e = quantity(d)
            s = rnd.choice('+-')
            return '(%s%s%s)' % (a, s, b), x + y if s == '+' else x - y, d
    if k < .4: return '(%s)^2' % a, x * x, tuple(2 * i for i in d)
    if k < .5: v = value(); return '%s*%s' % (v, a), float(v) * x, d
    b, y, e = quantity()
    if k < .8: return '%s*%s' % (a, b), x * y, tuple(i + j for i, j in zip(d, e))
    return '(%s)/(%s)' % (a, b), x / y, tuple(i - j for i, j in zip(d, e))


todo = [expression(rnd.choice((1, 2, 2, 3))) for i in range(300)]
for (t, x, d), r in zip(todo, units([t for t, x, d in todo])):
    if r[1]: check(t, 'power of a unit' in r[1] or 'No unit for' in r[1] or '10^100' in r[1], r); continue
    v, e = read(r[0])
    size = 1e-8 * abs(x) + (1e-9 * abs(x) if '-' not in t else 1e-6 * abs(x))
    check(t, e == d and abs(v - x) <= size, (r, v, x, d))
bad = []
while len(bad) < 60:
    a, b = quantity(), quantity()
    if a[2] != b[2]: bad.append(rnd.choice(('%s+%s', '%s-%s', '%s>%s')) % (a[0], b[0] if rnd.random() < 2 else ''))
bad = [t if '>' not in t else re.sub(r'>[\d.]+', '>', t) for t in bad]
for t, r in zip(bad, units(bad)):
    check(t, r[0] == 'Conversion ERROR' and re.match(r"Can't (add|change) .+ (and|to) .+", r[1]), r)

# 3 ---- written cases: line, answer, the start of the reason or note
CASES = [l.rstrip('\n').split('\t') for l in open(HERE + '/v210units_ref/cases.txt') if l.strip() and l[0] != '#']
for c, r in zip(CASES, units([c[0] for c in CASES])):
    want = c[2] if len(c) > 2 else ''
    check(c[0], r[0] == c[1] and (r[1] or r[2]).startswith(want) and bool(want) == bool(r[1] or r[2]), (r, c[1:]))

# 4 ---- by keys
def kinds():
    """the lists as the part has them (units.c, kinds[]), read from its text"""
    s = open(HERE + '/../src/units.c', encoding='latin1').read()
    s = s[s.index('kinds[] = {'):]; s = s[:s.index('\n};')]
    s = re.sub(r'\bMU\b', '"u-"', s); s = re.sub(r'\bSQ\b', '"^2"', s); s = re.sub(r'\bCB\b', '"^3"', s); s = re.sub(r'\bOHM\b', '"ohm"', s); s = re.sub(r'\bDG\b', '"deg"', s)
    return [''.join(re.findall(r'"([^"]*)"', l)).split('|') for l in s.split('\n')[1:]]
KINDS = kinds()
CONST = {'c': 1, 'h': 2, 'e': 3, 'NA': 4, 'k': 5, 'G': 6, 'R': 7, 'g': 8}
def go(i): return [str(i)] if i <= 9 else ['DOWN'] * (i - 1) + ['OK']


class Keys:
    """what is pressed: text with units in [ ], constants in { }"""
    def __init__(self): self.recent = []
    def unit(self, u, to=False):
        k = ['SHIFT', 'VARIABLE'] if not to else []
        if u in self.recent: k += go(1 + self.recent.index(u))
        else:
            i = next(i for i, l in enumerate(KINDS) if u in l[1:])
            k += go(len(self.recent) + (2 if to else 3) + i) + go(KINDS[i].index(u))
        self.recent = ([u] + [x for x in self.recent if x != u])[:5]
        return k
    def line(self, t):
        names = {'*': 'MUL', '/': 'DIV', '+': 'PLUS', '-': 'MINUS', '(': 'LPAR', ')': 'RPAR', '.': 'DOT', '^2': 'SQUARE'}
        k = []
        for m in re.finditer(r'>\[([^]]+)\]|\[([^]]+)\]|\{(\w+)\}|\^2|=>(\w)|1/2|<([^>]*)>|.', t):
            s = m[0]
            if m[1]: k += ['SHIFT', 'VARIABLE'] + go(len(self.recent) + 2) + self.unit(m[1], True)
            elif m[2]: k += self.unit(m[2])
            elif m[3]: k += ['SHIFT', 'VARIABLE', 'UP', 'OK'] + go(CONST[m[3]])
            elif m[5]: k += m[5].split()
            elif s == '1/2': k += ['1', 'FRAC', '2', 'RIGHT']
            else: k.append(names.get(s, s))
        return k


def screen(keys, **env):
    p = subprocess.run([SIM] + keys, env=dict(ENV, SIM_TEXTLOG='1', SIM_MATHLOG='1', **env), capture_output=True, timeout=60)
    return re.split(r'(?:^|\n)KEY ', p.stderr.decode('latin1'))[-1], p
def show(t):
    t = re.sub(r'\\x([0-9a-f]{2})', lambda m: chr(int(m[1], 16)), t)
    for a, b in ((b'\xe6\x9e', '>'), (b'\xe5\xc2', '^2'), (b'\xe5\xc3', '^3'), (b'\xe5\x58', 'ohm'), (b'\x9c', 'deg'), (b'\xe6\x4b', 'u-')): t = t.replace(a.decode('latin1'), b)
    return t


EXAM = [
    ('60[km/h]*15[min]', '15[km]'),                                              # speed, distance, time
    ('1/2*3[kg]*(4[m/s])^2', '24[J]'),                                           # kinetic energy
    ('12[V]/4[ohm]', '3[A]'),
    ('25[g]/40[g/mol]', '0.625[mol]'),
    ('100[kPa]*2.4[dm^3]/({R}*298[K])', '0.09686'),                             # pV = nRT
    ('{h}*{c}/500[nm]', '3.97289'),                                              # photon energy (J)
    ('0.5[kg]*4200[J/(kg K)]*(80[degC]-20[degC])', '126000[J]'),                 # a difference in degrees C
    ('70[kg]*9.81[N/kg]', '686.7[N]'),
    ('54[g]/20[cm^3]', '2.7[g/cm^3]'),
    ('0.1[mol]/250[cm^3]', '0.4[mol/dm^3]'),
    ('20[degC]>[K]', '293.15[K]'),
]
for t, want in EXAM:
    s, p = screen(['1'] + Keys().line(t) + ['EXE'], SIM_APP='os')
    rows = [show(l.split(' ', 3)[3]) for l in s.split('\n') if l.startswith('MATH ') and len(l.split(' ', 3)) > 3]
    check('keys: ' + t, any(r.startswith(want) for r in rows), rows)
def says(what, keys, *want, **env):
    s = show(screen(keys, **env)[0])
    check(what, all(w in s for w in want), s[-600:])
says("5 m + 3 s: says why", ['1'] + Keys().line('5[m]+3[s]') + ['EXE'], 'Conversion ERROR', "Can't add m and s", SIM_APP='os')
k = Keys().line('5[km/h]*20[min]') + ['EXE']
says('FORMAT: the units it can be in', ['0'] + k + ['FORMAT'], 'Convert to', '1 significant figure', '1666.667')
says('FORMAT: metres', ['0'] + k + ['FORMAT', '3'], '1666.666667[m]')
says('FORMAT: significant figures', ['0'] + k + ['FORMAT', '2'], '2[km]')
says('FORMAT: base units', ['0'] + Keys().line('6[J]') + ['EXE', 'FORMAT'], 'kg m')
says('TOOLS: Working', ['0'] + k + ['TOOLS', 'OK'], 'In', 'SI')
says('the TOOLS menu has Units', ['0', 'TOOLS'] + ['DOWN'] * 8, 'Units')
says('search', ['0', 'SHIFT', 'VARIABLE', '1', 'LPAR', '7', 'OK'], 'kilometre', '[km/h]')
says('search finds a constant', ['0', 'SHIFT', 'VARIABLE', '1', '4', 'RPAR', 'XTT', 'OK'], 'Planck constant')
says('nothing found', ['0', 'SHIFT', 'VARIABLE', '1', 'PLUS', 'PLUS', 'PLUS', 'OK'], 'No unit has that name')
# M (a letter) after 3 is stored in it: 5M is 15, with no unit; kept with the add-in's file: Ans and B have their units after a restart
M, TO = ['ALPHA', '7'], ['SHIFT', 'VARIABLE']
def answers(keys, **env): return [show(l.split(' ', 3)[3]) for l in screen(keys, **env)[0].split('\n') if l.startswith('MATH ') and len(l.split(' ', 3)) > 3]
store = scratch.path('store'); os.makedirs(store, exist_ok=True)

check('M is a letter, not metres', answers(['0', '3', 'SHIFT', 'XTT'] + M + ['EXE', '5'] + M + ['EXE'])[-2:] and '15' in answers(['0', '3', 'SHIFT', 'XTT'] + M + ['EXE', '5'] + M + ['EXE']))
K = Keys()
one = ['1'] + K.line('20[degC]') + ['SHIFT', 'XTT', 'ALPHA', 'FRAC', 'EXE'] + K.line('3[m]') + ['SHIFT', 'XTT', 'ALPHA', 'XTT', 'EXE', 'HOME', 'SHIFT', 'AC']
answers(one, SIM_APP='os', SIM_STORE=store)
a = answers(['1', 'ALPHA', 'XTT', 'MUL', '2', 'EXE'], SIM_APP='os', SIM_STORE=store)
check('A has its unit after a restart', '6[m]' in a, a)
s = show(screen(['1', '5'] + TO, SIM_APP='os', SIM_STORE=store)[0])
check('the list starts with the units used last', re.search(r'\[m\]\n(?:.*\n)*?.*\[degC\]\n(?:.*\n)*?.*Search', s), s[-500:])
a = answers(['1', 'ALPHA', 'FRAC'] + K.line('>[K]') + ['EXE'], SIM_APP='os', SIM_STORE=store)
check('B in kelvin after a restart', any('293.15[K]' in x for x in a), a)
# the ohm's sign: Casio's own character for it (0xe557, next to it, is Psi)
check('ohm is Omega in Casio\'s characters', '{ 0x3a9, 0xe558 }' in open(HERE + '/../src/chars_map.h').read() and 'OHM "\\xe5\\x58"' in open(HERE + '/../src/unit_table.h').read())
# + off: as the OS (its frames were compared): a unit alone is a Syntax ERROR, a conversion a plain number
off = units(['5[km]', '5[km]+3[m]', '5[km]>[m]', '5[km]>[m]^2', '5[km]>[kg]', '2+5[km]>[m]', '2/4[km]>[m]', '~5[degC]>[K]'], True)
check('+ off', [r[0] for r in off] == ['Syntax ERROR', 'Syntax ERROR', '5000', '25000000', 'Conversion ERROR', '5002', '5e-04', '268.15'], off)
s = show(screen(['0', 'SHIFT', 'VARIABLE'], SIM_VANILLA='1')[0])
check('+ off: SHIFT VARIABLE does nothing', 'Units' not in s, s[-300:])

print('passed %d of %d' % (ok, n))
