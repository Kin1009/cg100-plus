#!/usr/bin/env python3
"""V210GCSENOTES: how the notes of the GCSE sciences are written (cgos/notes/gcsebio, gcsechem, gcsephys; docs/reports/REPORT-v210gcsenotes.md).
What tools/notes.py checks of every subject's notes (characters, maths, links, drawings) is v210notestest's.
    tests/v210gcsenotestest.py [-v] [FOLDER]      (FOLDER: other notes than cgos/notes)
1. finds     the rules below find what they are for: one bad line each, and leave a good one alone
2. rules     each subject's notes keep them: a cross is a mistake and no advice, no shouting, tables as wide as their heads,
             no word wider than its box, a practical's number with its own specification, what is on the equation sheet, who it is for
3. drawings  what was drawn wrong once: the numbers in the drawing are the ones of the text
4. search    what a student types on HOME finds the topic, and it opens
Prints 'passed N of M'."""
import scratch
import os
for k in [k for k in os.environ if k.startswith('SIM_') and k != 'SIM_JOBS']: del os.environ[k]
import contextlib, io, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import notes
VERB = '-v' in sys.argv
where = [a for a in sys.argv[1:] if a != '-v']
NOTES = os.path.abspath(where[0]) if where else notes.NOTES
SPEC = {'gcsebio': '8461', 'gcsechem': '8462', 'gcsephys': '8463'}
passed = total = 0


def check(name, ok, info=''):
    global passed, total
    total += 1; passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, '' if ok else str(info)[:1500]))


#--- The rules: each takes a note's lines (head and all) and its subject, and gives the lines that break it
ADVICE = re.compile(r"^! *(\*\*)?(do not|don['’]t|never|always|remember|make sure|check|use|say|state|give|show|write|convert|mention|name|include|link|explain|"
                    r"count|draw|label|quote|put|look|avoid|be careful|take care|watch|note|think|learn|know|read|answer|keep|start|split|describe)\b(?! *\")", re.I)
WORDS_IN_CAPITALS = set('DNA RNA AIDS HIV TMV STD IVF FSH ADH TSH ATP MRSA GCSE AQA CNS SARS LDR LED NHS UVA UVB PET LDPE HDPE POE RFM RAM PANIC LEFT RIGHT CATALOG TOOLS HOME'.split())
def plain(l): return re.sub(r'\$\$?[^$]*\$\$?|\]\([^)]*\)', ' ', l)
def body(ls):
    """(line, its number, in a drawing)"""
    k = next((i for i, l in enumerate(ls) if l.startswith('# ')), 0)
    fig = False
    for i, l in enumerate(ls[k:], k + 1):
        if l.startswith('```'): fig = not fig
        elif not l.startswith('find:'): yield l, i, fig
def advice(ls, s): return [i for l, i, f in body(ls) if not f and ADVICE.match(l)]
def shouting(ls, s):
    return [i for l, i, f in body(ls) if (not f and re.search(r'[A-Za-z)*]!(["*)]| |$)', plain(l)))
            or any(w not in WORDS_IN_CAPITALS and re.search('[^CHNOS]', w) for w in re.findall(r'(?<![\w.^_/-])[A-Z]{4,}(?![\w/])', plain(l))) or re.search(r'\bshifted!', l)]
def not_asked(ls, s): return [i for l, i, f in body(ls) if re.search(r'not (required|needed|examined|tested)( to know)? (at|for|in|by) (GCSE|AQA)|AQA (does not|doesn|won)', l)]
def tables(ls, s):
    out, wide = [], 0
    for l, i, f in body(ls):
        if f or not l.startswith('|'): wide = 0; continue
        n = len(re.sub(r'\$\$?[^$]*\$\$?', 'x', l).strip().strip('|').split('|')) if re.match(r'^\|[-: |]+\|$', l) or wide else 0
        n = n or len(re.sub(r'\$\$?[^$]*\$\$?', 'x', l).strip()[1:-1].split('|'))
        if wide and len(re.sub(r'\$\$?[^$]*\$\$?', 'x', l).strip()[1:-1].split('|')) != wide: out.append(i)
        wide = wide or n
    return out
def practicals(ls, s):
    """RP3 has another number in every specification and in 8464"""
    return [i for l, i, f in body(ls) if re.search(r'\bRP ?\d', l) and re.search(r'\b846[1-4]\b', l) and set(re.findall(r'\b846[1-4]\b', l)) != {SPEC[s]}]
def sheet(ls, s): return [i for l, i, f in body(ls) if s == 'gcsephys' and re.search(r'\$\$ *learn\b', l)]          # (AQA prints every one until 2027: all "given")
def for_whom(ls, s):
    t = ' '.join(l for l, i, f in body(ls) if not f)
    ref = next((l for l in ls if l.startswith('ref:')), 'ref: 0')
    return [] if re.match(r'ref: *(aqa )?0', ref) or 'Combined Science' in t else [1]
RULES = [('a cross is a mistake, no advice', advice, '! Never write the unit twice.', '! "Mass is a force." It is measured in kilograms.'),
         ('no ! at the end, no capitals for emphasis', shouting, 'It is NEVER negative.', 'HIV and DNA are short names. 3! is 6.'),
         ('nothing about what is not asked', not_asked, 'Their names are not needed at GCSE.', 'Oxygen is not needed.'),
         ('a table is as wide as its head', tables, '| a | b |\n|---|---|\n| 1 | 2 | 3 |', '| a | b |\n|---|---|\n| 1 | $|x|$ |'),
         ('a practical has the number of its own specification', practicals, 'The practical is RP3 in 8462/8463.', 'The practical is RP3 in 8463.'),
         ('an equation of the sheet says so', sheet, '$$F = m a$$ learn', '$$F = m a$$ given'),
         ('Combined Science or not', for_whom, 'Cells divide.', 'Cells divide.\nAlso in Combined Science.')]
HEAD = 'ref: 4.1\ngroup: g\nfind: x\n\n# T\n\n'
def lines(t): return t.split('\n')

#--- 1. The rules find what they are for
for name, rule, bad, good in RULES:
    s = 'gcsephys'
    check('1. found: ' + name, rule(lines(HEAD + bad), s) and not rule(lines(HEAD + good), s), (rule(lines(HEAD + bad), s), rule(lines(HEAD + good), s)))
check('1. found: shifted!', shouting(lines(HEAD + 'The curve has shifted!'), 'gcsechem'))
class Args: board = theme = None; cover = False; no_picture = True; out = tempfile.mkdtemp()
def one(text, name='gcsebio/t.md'):
    p = os.path.join(tempfile.mkdtemp(), name)
    os.makedirs(os.path.dirname(p))
    open(p, 'w', encoding='utf-8').write(text)
    return notes.check(p, Args)
FIG = HEAD + 'Words.\n\n```fig 60\nbox 10 10 %d 36 "Chromosome"\n```\n'
t, ok = one(FIG % 50)
check('1. found: words wider than their box', not ok and 'words wider than their box: Chromosome' in t, t)
t, ok = one(FIG % 90)
check('1. ... and not in a box that is wide enough', 'wider than' not in t, t)
#    a table's line begins with no comma behind a bold word
def cells(k):
    p = os.path.join(Args.out, 'cell%d.txt' % k)
    open(p, 'w', encoding='utf-8').write('| a | b | c |\n|---|---|---|\n| one | %s bold **words**, more of them after it | x |\n' % ('i' * k))
    l = notes.sim(p, 't', '0', {'SIM_TEXTLOG': '1'}).stderr.decode('latin-1')
    rows = {}
    for x, y, t in re.findall(r'^TEXT (-?\d+) (-?\d+) (.*)$', l, re.M): rows.setdefault(int(y), []).append((int(x), t))
    left = min([x for r in rows.values() for x, t in r if t.startswith('ii')] or [0])
    return [t for r in rows.values() for x, t in r if x == left and t[:1] == ',']
got = [(k, cells(k)) for k in range(2, 40, 2)]
check('1. a line in a table begins with no comma', not any(c for _, c in got), got)

#--- 2. Every note keeps them
ALL = {}
for s in SPEC:
    d = os.path.join(NOTES, s)
    ALL[s] = {f: lines(open(os.path.join(d, f), encoding='utf-8').read()) for f in sorted(os.listdir(d)) if f.endswith('.md')}
    for name, rule, _, _ in RULES:
        bad = ['%s:%d' % (f, i) for f, ls in ALL[s].items() for i in rule(ls, s)]
        check('2. %s: %s' % (s, name), not bad, '%d: %s' % (len(bad), ' '.join(bad)))
pool = ThreadPoolExecutor(int(os.environ.get('SIM_JOBS', '8')))
drawn = [(s, f) for s in SPEC for f, ls in ALL[s].items() if any(l.startswith('```fig') for l in ls)]
res = list(pool.map(lambda x: notes.check(os.path.join(NOTES, *x), Args)[0], drawn))
for s in SPEC:
    bad = [f + ': ' + l.strip() for (q, f), t in zip(drawn, res) if q == s for l in t.split('\n') if 'WRONG' in l and 'drawing' in l]
    check('2. %s: nothing over the edge of a box or of a drawing' % s, not bad, '%d: %s' % (len(bad), ' '.join(bad)))

#--- 3. Drawings that were wrong once
def note(s, ref): return next(('\n'.join(ls) for f, ls in ALL[s].items() if f.startswith(ref + '-')), '')
def numbers(l): return [float(x) for x in re.findall(r'(?<![\w.])-?\d+(?:\.\d+)?', l)]
b = [numbers(l) for l in note('gcsebio', '4.7.4.2').split('\n') if l.startswith('box ')]
kg = [float(x) for x in re.findall(r'^text .*?(\d+) kg"', note('gcsebio', '4.7.4.2'), re.M)]
check('3. pyramid of biomass: the bars are to scale and centred', len(b) == len(kg) == 3 and all(abs(x[2] / max(y[2] for y in b) - k / max(kg)) < .006 for x, k in zip(b, kg))
      and max(x[0] + x[2] / 2 for x in b) - min(x[0] + x[2] / 2 for x in b) <= 1, (b, kg))
t = note('gcsebio', '4.6.1.5')
row = {}
for m in re.finditer(r'^box (\d+) (\d+) .*"([ACGT])"', t, re.M): row.setdefault(m[1], []).append(m[3])
check('3. DNA: A opposite T, C opposite G', len(row) >= 4 and all(''.join(sorted(v)) in ('AT', 'CG') for v in row.values()), row)
t = note('gcsebio', '4.2.2.4')
head = next((l for l in t.split('\n') if l.startswith('|')), '')
check('3. heart disease: the table has one line under its head', head.count('|') == next((l for l in t.split('\n') if re.match(r'^\|-', l)), '').count('|') > 2, head)

#--- 4. The search on HOME, with the three subjects taken
out = tempfile.mkdtemp()
with contextlib.redirect_stdout(io.StringIO()): notes.build(out, [NOTES], False)
LET = dict(zip('abcdefghijklmnopqrstuvwxyz ', 'XTT FRAC SQRT POW SQUARE EXP COMMA SIN COS TAN LPAR RPAR 7 8 9 4 5 6 MUL DIV 1 2 3 PLUS MINUS 0 DOT'.split()))
class Run:
    def __init__(self, words, more='', subj=','.join(SPEC)):
        e = dict(os.environ, SIM_APP='os', SIM_FULL='1', SIM_TEXTLOG='1', SIM_ROWLOG='1', SIM_NOTES=out, SIM_SUBJ=subj)
        r = subprocess.run([notes.SIM, 'CATALOG'] + [LET[c] for c in words] + more.split(), env=e, capture_output=True, timeout=120)
        log = r.stderr.decode('latin-1')
        self.rc = r.returncode
        self.all = ' | '.join(re.findall(r'^TEXT -?\d+ -?\d+ (.*)$', log[max(log.rfind('\nKEY '), 0):], re.M))
        found = log[log.rfind('\nFOUND ') + 1:]
        self.names = [x.split('|')[1] for x in re.findall(r'^TOPICNOTE (.*)$', found, re.M)] if '\nFOUND ' in log else []
Q = [('gcsebio', 'osmosis', '4.1.3.2'), ('gcsebio', 'mitosis', '4.1.2.2'), ('gcsebio', 'pyramid of biomass', '4.7.4.2'), ('gcsebio', 'quadrat', '4.7.2.1'), ('gcsebio', 'insulin', '4.5.3.2'),
     ('gcsebio', 'punnett square', '4.6.1.6'), ('gcsebio', 'resistant bacteria', '4.6.3.7'), ('gcsechem', 'electrolysis', '4.4.3'), ('gcsechem', 'haber process', '4.10.4'), ('gcsechem', 'fractional distillation', '4.7.1'),
     ('gcsechem', 'reaction profile', '4.5.1.2'), ('gcsechem', 'dot and cross', '4.2.1'), ('gcsephys', 'specific heat capacity', '4.1.1.3'), ('gcsephys', 'half life', '4.4.2'), ('gcsephys', 'stopping distance', '4.5.6'),
     ('gcsephys', 'transformer', '4.7.3'), ('gcsephys', 'red shift', '4.8.2')]
r = list(pool.map(lambda q: Run(q[1]), Q))
for (s, w, ref), x in zip(Q, r):
    check('4. %s: %s' % (s, w), any(n.startswith(ref) for n in x.names[:3]), x.names[:8])
r = list(pool.map(lambda q: Run(q[0], 'OK', q[1]), [('pyramid of biomass', 'gcsebio'), ('haber process', 'gcsechem'), ('red shift', 'gcsephys'), ('pyramid of biomass', 'maths')]))
check('4. OK opens it', all(x.rc == 0 and re.search(w, x.all) for x, w in zip(r, ('4.7.4.2 Pyramids', r'4\.10\.4', r'4\.8\.2'))), [x.all[:300] for x in r[:3]])
check('4. only for a subject that is taken', not r[3].names, r[3].names)
print('passed %d of %d' % (passed, total))
