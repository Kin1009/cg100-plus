"""v210work: one command's Working as the calculator shows it, readable (v210workingtest.py, v210worksweep.py)."""
import os, re, subprocess
SIM = os.environ.get('SIM', '../sim/build/sim')
CODES = [(b'\xe6\x47', 'θ'), (b'\xe6\x4f', 'π'), (b'\xe6\xbb', '∫'), (b'\xe5\xbe', '±'), (b'\x11', '≠'), (b'\xe5\xca', '⁻¹')] + \
        [(bytes([0xe5, 0xc0 + d]), '⁰¹²³⁴⁵⁶⁷⁸⁹'[d]) for d in range(10)] + \
        [(b'\x86', '√'), (b'\xb9', '÷'), (b'\xa9', '×'), (b'\x87', '-'), (b'\x99', '-'), (b'\x90', 'x'),
         (b'\x9c', '°'), (b'\x10', '≤'), (b'\x12', '≥'), (b'\xb1', '±'), (b'\xbb', '÷')]
def readable(b):
    out, i = [], 0
    while i < len(b):
        for c, t in CODES:
            if b.startswith(c, i): out.append(t); i += len(c); break
        else: out.append(chr(b[i])); i += 1
    return ''.join(out)
def run(cmds, **env):
    e = dict(os.environ, SIM_WORKROWS='1', **env)
    for k in ('SIM_VANILLA', 'SIM_LOWER', 'SIM_RAD', 'SIM_DEG'): e.pop(k, None)
    e.update(env)
    return subprocess.run([SIM, '--cas'] + cmds, env=e, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, timeout=120).stderr
def rows_of(cmd, **env):
    env.setdefault('SIM_DEG', '1')
    return [readable(l[6:]) for l in run([cmd], **env).split(b'\n') if l.startswith(b'    | ')]
SUP = dict(zip('⁰¹²³⁴⁵⁶⁷⁸⁹', '0123456789'))
def norm(s):
    s = re.sub('[⁰¹²³⁴⁵⁶⁷⁸⁹]+', lambda m: '^' + ''.join(SUP[c] for c in m.group()), s)
    s = s.lower().replace('÷', '/').replace(' ', '').replace('−', '-')
    while True:                         # brackets round one product or number go, as a drawn fraction or power has none
        for m in re.finditer(r'\(', s):
            i, d = m.start(), 0
            for j in range(i, len(s)):
                d += (s[j] == '(') - (s[j] == ')')
                if not d: break
            if d or (i and (s[i - 1].isalpha() and s[i - 1] not in 'x' or s[i - 1] == '√')): continue
            inner, k, plain = s[i + 1:j], 0, True
            for n, c in enumerate(inner):
                k += (c == '(') - (c == ')')
                if not k and (c in '+=/,<>' or c == '-' and n and inner[n - 1] != '^'): plain = False
            if plain and inner and not (s[j + 1:j + 2] == '^' and len(inner) > 1): break
        else: return s
        s = s[:i] + inner + s[j + 1:]
