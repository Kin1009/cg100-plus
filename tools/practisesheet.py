#!/usr/bin/env python3
"""200 of Practise's questions with their answers, written out to be read by a person: docs/PRACTISE-QUESTIONS.md.
    tools/practisesheet.py [seed] > docs/PRACTISE-QUESTIONS.md      (after cgos/sim/build.sh)
Every way of the maths types, and forms of every science subject at even steps."""
import os, re, subprocess, sys
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, ROOT + '/cgos/tests')
import v210pract_read as rd
SEED = int(sys.argv[1]) if len(sys.argv) > 1 else 0
out = subprocess.run([os.path.abspath(ROOT + '/cgos/sim/build/sim')], capture_output=True, env=dict(os.environ, SIM_APP='practise', SIM_SEEDS=str(SEED + 1))).stdout
UP = str.maketrans('0123456789-', '⁰¹²³⁴⁵⁶⁷⁸⁹⁻')
def maths(t):
    t = t.replace('~', '-').replace('`dg', '°')
    t = re.sub(r'\*10\^\((-?\d+)\)', lambda m: '×10' + m[1].translate(UP), t)
    t = re.sub(r'\^\((-?\d+)\)', lambda m: m[1].translate(UP), t)
    while '((' in t:                    # ((a)/(b)), the innermost first
        n = re.sub(r'\(\(((?:[^()]|\([^()]*\))*)\)/\(((?:[^()]|\([^()]*\))*)\)\)', lambda m: '/'.join('{%s}' % p if re.search(r'[-+ ()]|[0-9][a-z]', p.lstrip('-')) else p for p in (m[1], m[2])), t)
        if n == t: break
        t = n
    t = t.replace('{', '(').replace('}', ')')
    t = re.sub(r'(\d+/\d+)pi', r'(\1)π', t).replace('xY', 'xy').replace('Kx', 'kx')
    return re.sub(r'(?<![A-Za-z])[XYZWTNKR](?![A-Za-z])|ZW', lambda m: m[0].lower(), t).replace('theta', 'θ').replace('*', '×').replace(',', ', ')
def words(t): return ''.join(maths(p) if i % 2 else p for i, p in enumerate(t.split('$')))
rows = {}
for q in rd.maths(out):
    if q.seed == SEED: rows.setdefault(q.subject, []).append((q.name, words(q.ask), ' '.join(x for x in (q.label, maths(q.answer), q.unit) if x)))
n = 200 - sum(map(len, rows.values()))
sci = [q for q in rd.read(out) if q.seed == SEED and not q.fail and q.subject != 'Computer Science']
for q in [sci[i * len(sci) // n] for i in range(n)]:
    given = ', '.join('%s%s %s%s' % (a, ' ' + s if s else '', '= ' * bool(rd.number(v) is not None) + (maths(v) if rd.number(v) is not None else v), ' ' + u if u else '') for a, s, v, u in q.rows)
    ans = maths(q.answer) + (' ' + q.unit if q.unit else '')
    rows.setdefault(q.subject, []).append((q.name, '%s. Find %s%s.' % (given, q.find[:1].lower() + q.find[1:] if q.find[1:2].islower() else q.find, ' ' + q.symbol if q.symbol else ''), ans))
print('# 200 questions of Practise\n\nWritten by `tools/practisesheet.py`, to be read by a person: one question of each way for maths, every third or fourth way for the sciences.\nThe numbers are new each time on the calculator; the words and the ranges are in `cgos/src/practise_maths.inc` and `cgos/src/practise_sci.inc`.')
k = 0
for s, l in rows.items():
    print('\n## %s\n' % s)
    for name, ask, ans in l:
        k += 1
        print('%d. **%s.** %s *%s*' % (k, name, ask, ans))
