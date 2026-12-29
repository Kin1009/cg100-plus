#!/usr/bin/env python3
"""V210NOTES: the subjects' notes on the calculator build in cgemu: their part and their files are found, a topic is the same picture as in the
simulator, a drawing moves, the search finds them, a damaged file gives a message; and the times: HOME and a search with the files there and
without. (cgemu has no caches or bus waits: a real calculator is some 2 times slower.)
    python3 tests/v210notesemutest.py [-v]"""
import contextlib, io, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
os.environ['CG_V200ANIM_WORK'] = os.path.join(os.environ.get('CG_V200ANIM_WORK') or os.path.join(HERE, 'out'), 'notesemu')
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import v200animemu as A
import notes
from PIL import Image
from concurrent.futures import ThreadPoolExecutor
passed = total = 0


def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or '-v' in sys.argv: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info))


need = A.missing()
if need: print('needs: %s' % need); sys.exit(1)
A.build()
D = A.WORK + '/packs'
os.makedirs(D, exist_ok=True)
with contextlib.redirect_stdout(io.StringIO()): notes.build(D, [os.path.join(HERE, '..', 'notes')], False)
P = D + '/.CGNPHYS.CGP'
b = bytearray(open(P, 'rb').read())
b[-9] ^= 0x41
open(D + '/bad.cgp', 'wb').write(b)
open(D + '/s.txt', 'w').write('CG100+ subjects 1\nmaths=aqa\nphysics\n')
OPTS = {'full': 1, 'CASHOME': 1, 'STARTANIM': 0, 'MENUANIM': 0}
SUBJ = ((D + '/s.txt', 'CGSUBJ.TXT'),)
none, there, bad = [A.installed(n, OPTS, files=SUBJ + f) for n, f in (('none', ()), ('there', ((P, '.CGNPHYS.CGP'),)), ('bad', ((D + '/bad.cgp', '.CGNPHYS.CGP'),)))]
LET = dict(zip('abcdefghijklmnopqrstuvwxyz ', 'XTT FRAC SQRT POW SQUARE EXP COMMA SIN COS TAN LPAR RPAR 7 8 9 4 5 6 MUL DIV 1 2 3 PLUS MINUS 0 DOT'.split()))
T = lambda w: ' '.join(LET[c] for c in w)
keys = lambda s, w=700: [x for k in s.split() for x in ('press=' + k, 'wait=%d' % w)]
FRAMES = ['%x' % A.sym(n) for n in ('__wrap_dupdate'.lstrip('_'), 'os_update_rows')]


def run(name, state, before, key, wait=2500, w=700):
    """key after before: the ms until its last frame, the picture then"""
    p = '%s/%s.png' % (A.WORK, name)
    o = A.drv('load=' + state, *keys(before, w), 'slice=1', *['bpt=%s:200' % f for f in FRAMES], 't0', 'down=' + key, 'wait=60', 'up=' + key, 'wait=%d' % wait, 'shot=' + p)
    t = [t for _, t in A.hits(('\n' + o)[('\n' + o).rfind('\nt0\n'):], *FRAMES) if t < wait]
    return t[0] if t else 0, None if 'FAULT' in o or not os.path.exists(p) else Image.open(p).convert('RGB'), o


def sim(*k):
    e = {n: v for n, v in os.environ.items() if not n.startswith('SIM_')}
    r = subprocess.run([notes.SIM, *' '.join(k).split()], env=dict(e, SIM_APP='os', SIM_NOTES=D, SIM_SUBJ='maths=aqa,physics', SIM_FULL='1'), capture_output=True, timeout=120)
    return Image.open(io.BytesIO(r.stdout)).convert('RGB')


def same(a, b):                                          # below the title. (the driver's shot is the OS's part of the panel, 384 x 216)
    cut = lambda i: i.crop((6, 22, 390, 216) if i.width == 396 else (0, 22, 384, 216)).tobytes()
    return a is not None and cut(a) == cut(b)


S = 'SHIFT CATALOG '
W = 'resonance'
jobs = dict(open=(there, S + T('simple harmonic') + ' DOWN', 'EXE', 4000), next=(there, S + T('simple harmonic') + ' DOWN' + ' EXE', 'PGDOWN'), fig=(there, S + T('simple harmonic') + ' DOWN' + ' EXE PGDOWN', 'PGDOWN'),
            bad=(bad, S + T('simple harmonic') + ' DOWN', 'EXE'), home0=(none, 'RIGHT', 'RIGHT'), home1=(there, 'RIGHT', 'RIGHT'),
            icon=(there, 'LEFT', 'EXE'),
            **{'%s%d' % (n, i): (s, S + T(W[:i]), LET[W[i]]) for n, s in (('none', none), ('there', there)) for i in range(len(W))})
with ThreadPoolExecutor(6) as pool: R = dict(zip(jobs, pool.map(lambda n: run(n, *jobs[n]), jobs)))
check('a topic opens in 250 ms', 0 < R['open'][0] < 250, '%.0f ms %s' % (R['open'][0], R['open'][2][-200:] if not R['open'][0] else ''))
for n, more in (('open', ''), ('next', ' PGDOWN'), ('fig', ' PGDOWN PGDOWN')):
    check('... as in the simulator: ' + n, same(R[n][1], sim('CATALOG', T('simple harmonic'), 'DOWN EXE', more)), '%s/%s.png' % (A.WORK, n))
check('a page on in 100 ms', 0 < R['next'][0] < 100 and 0 < R['fig'][0] < 100, '%.0f %.0f ms' % (R['next'][0], R['fig'][0]))
check('a damaged file: a message, and it goes on', R['bad'][1] is not None and not same(R['bad'][1], R['open'][1]) and len(R['bad'][1].getcolors(99999)) > 1, 'bad.png')
check('Notes on HOME opens: as in the simulator', same(R['icon'][1], sim('LEFT EXE')) and 0 < R['icon'][0] < 250, '%.0f ms %s/icon.png' % (R['icon'][0], A.WORK))
check('HOME is as fast', abs(R['home1'][0] - R['home0'][0]) < 5, '%.0f ms, without %.0f' % (R['home1'][0], R['home0'][0]))
a, b = [[R['%s%d' % (n, i)][0] for i in range(len(W))] for n in ('there', 'none')]
check('a letter in HOME\'s search: at most 15 ms more', all(x and y and x - y < 15 for x, y in zip(a, b)), '%s, without %s' % ([round(x) for x in a], [round(x) for x in b]))
print('v210notesemutest: passed %d of %d' % (passed, total))
sys.exit(passed != total)
