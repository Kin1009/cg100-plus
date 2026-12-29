#!/usr/bin/env python3
"""v210landtest: tab bars and lit rows of the other languages in a theme (V210LAND, docs/reports/REPORT-v210land.md).
    tests/v210landtest.py [-v]          LAND_SIM=path: another simulator      ROUTES=n: every n-th screen route (2)
A theme finds a tab bar and a lit row by their black (theme.c). A long word ("Configuration") took a tab bar below half black, and
its two tabs changed places; an accent on a capital ("\u00c9q:") cut a lit row in two. Casio's own colours say what is right:
   (And Recursion's, in every language, English too: seen first here.)
1. tab bars: where a language's bar has, in Light, the same rows above and below its words as the English one, it has the same
   in a theme too. Screens: the ones named here and crashhunt's routes;
2. lit rows: a black line of 60 columns or more in Light is one colour in the theme, from end to end;
3. the two screens it was seen on: the active tab is the selection's colour, the whole of the lit row the selection's.
Prints 'passed N of M'."""
import io, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
import scratch
from sciplay import LET
SIM = os.path.abspath(os.environ.get('LAND_SIM', '../sim/build/sim'))
VERB = '-v' in sys.argv
LANGS = 'fr es pt it nl'.split()
THEMES = {'Dark': '1', 'Sunset': '7'}               # (one dark, one light, without a pattern of their own on the bars)
passed = total = 0

def check(name, bad, info=''):
    """bad: what is wrong (nothing: passed)"""
    global passed, total
    total += 1
    passed += not bad
    if bad or VERB: print('%-4s %s %s' % ('FAIL' if bad else 'ok', name, str(bad or info).replace('np.int64', '')[:700]))

def run(j):
    env, keys, lang, theme = j
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update({'SIM_APP': 'os', **env, 'SIM_LANGDIR': os.path.abspath('../sim/build')})
    if lang != 'en': e['SIM_LANG'] = lang
    if theme: e['SIM_THEME'] = theme
    p = subprocess.run([SIM] + keys.split(), capture_output=True, timeout=600, env=e, cwd='../sim')
    try: a = np.asarray(Image.open(io.BytesIO(p.stdout)).convert('RGB'), dtype=np.int32)
    except Exception: return None
    if a.shape[:2] != (216, 384): return None           # (Full Screen)
    return a[..., 0] << 16 | a[..., 1] << 8 | a[..., 2]

W = lambda s: 'CATALOG ' + ' '.join('DOT' if c == ' ' else LET[c] for c in s)
CMW = W('CHECK MY WORKING') + ' OK XTT SQUARE EXE XTT EXE NEXTTAB'
TRIG = W('TRIG EQUATION') + ' OK'
S = [({}, CMW), ({}, TRIG)]
routes = [l.rstrip('\n').split(' | ') for l in open('crashhunt_routes.txt') if ' | ' in l and l.startswith('SIM_')]
for st, keys in routes[::int(os.environ.get('ROUTES', '2'))]:
    env = dict(x.split('=', 1) for x in st.split())
    if env.get('SIM_APP', 'os') == 'os' and not {'SIM_VANILLA', 'SIM_LANG', 'SIM_THEME', 'SIM_FULL'} & set(env): S.append((env, keys))

# the picture is the 384 x 216 frame; the tab bar its last 23 rows, the words from its 4th row to its 20th
FX, FY, FW, FH = 0, 0, 384, 216
T0 = FY + FH - 23
EDGE = [T0 + 1, T0 + 2, FY + FH - 3, FY + FH - 2]
def bar(a): return a[EDGE, FX:FX + FW]
def has_bar(a): return a is not None and 0.25 < (bar(a) == 0).mean() < 0.95 and (bar(a) == 0xf8fcf8).mean() > 0.05
def runs(row, least):
    e = np.flatnonzero(np.diff(np.concatenate(([0], (row == 0).astype(int), [0]))))
    return [(a, b) for a, b in zip(e[::2], e[1::2]) if b - a >= least]

def dotted(a):
    """a popup is up: every other pixel down the left edge black in Light; darkened in a theme, so asked of the picture in Light"""
    return bool((a[FY + 60:T0, 0] != a[FY + 61:T0 + 1, 0]).sum() > 60)
def tall(a, x, y):
    b = t = y
    while t > FY + 23 and a[t - 1, x] == 0: t -= 1
    while b < T0 - 1 and a[b + 1, x] == 0: b += 1
    return b - t + 1

with ThreadPoolExecutor(os.cpu_count()) as ex:
    J = [(i, l) for i in range(len(S)) for l in ['en'] + LANGS]
    light = dict(zip(J, ex.map(run, [(*S[i], l, None) for i, l in J])))
    tabs = [(i, l) for i, l in J if l != 'en' and has_bar(light[i, 'en']) and light[i, l] is not None and (bar(light[i, l]) == bar(light[i, 'en'])).all()]
    want = sorted({(i, l, t) for i, l in tabs for t in THEMES} | {(i, 'en', t) for i, _ in tabs for t in THEMES} | {(i, l, 'Dark') for i, l in J if l != 'en'})
    dark = dict(zip(want, ex.map(run, [(*S[i], l, THEMES[t]) for i, l, t in want])))

for l in LANGS:
    mine = [i for i, x in tabs if x == l]
    for t in THEMES:
        bad = [S[i][1][-70:] for i in mine if dark[i, l, t] is None or (bar(dark[i, l, t]) != bar(dark[i, 'en', t])).any()]
        check('%s, %s: the tab bars of %d screens are lit as the English ones' % (l, t, len(mine)), bad or (len(mine) < 40 and 'only %d screens' % len(mine)))
    bad, n = [], 0
    for i in range(len(S)):
        a, d = light[i, l], dark[i, l, 'Dark']
        if a is None or d is None or dotted(a): continue
        for y in range(FY + 23, T0):
            for x0, x1 in runs(a[y, FX:FX + FW], 60):
                # (a lit row, no popup's edge: black down both its ends for 14 rows)
                if min(tall(a, FX + x0 + 4, y), tall(a, FX + x1 - 5, y)) < 14: continue
                n += 1
                k = d[y, FX + x0 + 3:FX + x1 - 3]            # (a rounded end's last pixels are left out)
                if (k != k[0]).any(): bad.append((S[i][1][-60:], y, x0, x1))
    check('%s: %d black lines are one colour in the theme from end to end' % (l, n), bad or (n < 500 and 'only %d lines' % n), n)

pal = subprocess.run([SIM, '--palettes'], capture_output=True, text=True, env={**{k: v for k, v in os.environ.items() if not k.startswith('SIM_')}, 'SIM_APP': 'os'}, cwd='../sim').stdout
p = dict(re.findall(r'(\w+)=([0-9a-f]{4})', next(x for x in pal.split('\n') if x.startswith('PAL 1|'))))
def near(c, want):
    v = int(want, 16)
    return max(abs((c >> 16) - ((v >> 11) << 3)), abs((c >> 8 & 255) - ((v >> 5 & 63) << 2)), abs((c & 255) - ((v & 31) << 3))) <= 8
for l in LANGS:
    d = dark[0, l, 'Dark']
    check('%s: Check My Working: the tab of the result is lit, the other one the bar' % l, not (near(d[T0 + 2, FX + 290], p['sel']) and near(d[T0 + 2, FX + 90], p['bar'])), '')
bad, n = [], 0
for i, l, t in want:
    a, d = light[i, 'en'], dark[i, 'en', 'Dark'] if (i, 'en', 'Dark') in dark else None
    if (l, t) != ('en', 'Dark') or d is None or dotted(a): continue
    if light[i, 'fr'] is None or (light[i, 'fr'][T0 + 4:T0 + 20] == a[T0 + 4:T0 + 20]).all(): continue        # (no words: another black thing)
    white = max(runs((bar(a)[1] != 0xf8fcf8).astype(int), 1), key=lambda r: r[1] - r[0], default=(0, 0))
    if not 120 < white[1] - white[0] < 250: continue                                                         # (no tab)
    n += 1
    mid = (white[0] + white[1]) // 2
    other = 274 if mid < 192 else 108
    if not near(bar(d)[1][mid], p['sel']) or near(bar(d)[1][other], p['sel']): bad.append(S[i][1][-60:])
check('en: the lit tab is the selection colour, the other one is not: %d screens' % n, bad or (n < 40 and n), n)
d, a = dark[1, 'fr', 'Dark'], light[1, 'fr']
rows = [(y, r) for y in range(FY + 23, FY + 80) for r in runs(a[y, FX:FX + FW], 200)]
check('fr: Trig Equation: the whole lit row is the selection colour', not rows or [(y, r) for y, r in rows if not near(d[y, FX + r[0] + 6], p['sel']) or not near(d[y, FX + r[1] - 6], p['sel'])], len(rows))
print('passed %d of %d' % (passed, total))
sys.exit(passed != total)
