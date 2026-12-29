"""Practise's questions as the simulator prints them (SIM_APP=practise SIM_SEEDS=n), read for v210practest.py and tools/practisesheet.py"""
import re
GREEK = {0x40: 'α', 0x41: 'β', 0x42: 'γ', 0x43: 'δ', 0x44: 'ε', 0x45: 'ζ', 0x46: 'η', 0x47: 'θ', 0x4a: 'λ', 0x4b: 'µ', 0x4c: 'ν', 0x4f: 'π', 0x50: 'ρ', 0x51: 'σ', 0x53: 'τ', 0x55: 'φ', 0x57: 'ψ', 0x58: 'ω',
         0xb7: '≥', 0xb6: '≤', 0x91: '→'}
def text(b):
    """Casio's character codes as text"""
    o, i = '', 0
    while i < len(b):
        c = b[i]
        if c in (0xe5, 0xe6, 0xe7, 0x7f) and i + 1 < len(b):
            d = b[i + 1]
            i += 2
            if c == 0xe5 and 0xc0 <= d <= 0xc9: o += '⁰¹²³⁴⁵⁶⁷⁸⁹'[d - 0xc0]
            elif c == 0xe5 and 0xd0 <= d <= 0xd9: o += '₀₁₂₃₄₅₆₇₈₉'[d - 0xd0]
            elif c == 0xe5: o += {0xcc: '⁻', 0xca: '⁻¹', 0xcb: '⁺', 0x43: 'Δ', 0x58: 'Ω', 0xbe: '±', 0xde: 'ⁿ', 0x51: 'Σ'}.get(d, '<e5%02x>' % d)
            elif c == 0xe6: o += GREEK.get(d, '<e6%02x>' % d)
            else: o += '<%02x%02x>' % (c, d)
            continue
        o += {0xa9: '×', 0x87: '-', 0x99: '-', 0xb0: '°', 0x9c: '°', 0x90: 'x', 0xb9: '÷', 0x10: '≤', 0x12: '≥'}.get(c, chr(c) if 32 <= c < 128 or c in (11, 12) else '<%02x>' % c)
        i += 1
    return o
def number(t):
    m = re.fullmatch(r'\(?([~-]?)([\d.]+)(?:\*10\^\(([~-]?)(\d+)\))?\)?', t)
    return m and (-1 if m[1] else 1) * float(m[2]) * 10.0 ** ((-1 if m[3] else 1) * int(m[4] or 0))
class Q:
    """one question: subject, name, way, seed; rows [(name, symbol, value, unit)]; find, symbol, answer, unit, value, figures, kind"""
    def __init__(self, line):
        f = [text(x) for x in line.rstrip(b'\n').split(b'\t')]
        self.subject, self.name, self.way, self.seed = f[0], f[1], int(f[2]), int(f[3])
        self.fail = f[4] == 'FAIL'
        if self.fail: self.why = ' '.join(f[5:]); return
        self.rows = [r.split('\v') for r in f[4].split('\f') if r]
        self.find, self.symbol = f[5].split('\v')
        self.answer, self.unit, self.value, self.figures, self.kind = f[6], f[7], float(f[8]), int(re.match(r'\d+', f[9])[0]), f[9].lstrip('0123456789')
class M:
    """one maths question: subject, type (XS_...), way, seed, name; ask (its words, $maths$ between), how (the answer's letter), want, answer (as shown), label, unit, lines, end (its last row)"""
    def __init__(self, line):
        f = [text(x) for x in line.split(b'\t')]
        self.subject, self.type, self.way, self.seed = f[0], int(f[1]), int(f[2]), int(f[3])
        self.fail = f[4] == 'FAIL'
        if self.fail: self.why = ' '.join(f[5:]); return
        self.name, self.ask, self.how, self.want, self.answer, self.label, self.unit, self.lines, self.end = f[4:11] + [int(f[11]), int(f[12])]
is_maths = lambda l: l.split(b'\t')[1].isdigit()
def read(out): return [Q(l) for l in out.split(b'\n') if l.count(b'\t') > 3 and not is_maths(l)]
def maths(out): return [M(l) for l in out.split(b'\n') if l.count(b'\t') > 3 and is_maths(l)]
