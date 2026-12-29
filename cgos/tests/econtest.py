#!/usr/bin/env python3
"""E-CON5 (cgos/src/econ.c, docs/ECON5.md) in the simulator, against the sensor box's own code (econ_esp32/econ_core.h) on
made-up voltages (SIM_ECON). The expected values are worked out here from the voltages and f, not read from the app.
No screen pictures: it runs with any OS image. Prints 'passed N of M'."""
import os, re, subprocess, sys, tempfile
import scratch                       # (its temporary folders go when it ends)
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = HERE + '/../sim/build/sim'
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1; passed += bool(ok)
    if not ok or '-v' in sys.argv: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, str(info)[:600] if not ok else ''))
LET = dict(zip('ABCDEFGHIJKLMNOPQRSTUVWXYZ', 'XTT FRAC SQRT POW SQUARE EXP COMMA SIN COS TAN LPAR RPAR 7 8 9 4 5 6 MUL DIV 1 2 3 PLUS MINUS 0'.split()))
word = lambda w: ' '.join(LET[c] for c in w)

def run(keys, store=None, app='econ', **env):
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update(SIM_APP=app, SIM_TEXTLOG='1', SIM_MATHLOG='1', **env)
    if store: e['SIM_STORE'] = store
    p = subprocess.run([SIM] + keys.split(), capture_output=True, timeout=120, env=e)
    log = re.sub(r'\\x([0-9a-f]{2})', lambda g: chr(int(g.group(1), 16)), p.stderr.decode('latin-1'))
    texts = [l.split(' ', 3)[3] for l in log.split('\n') if re.match('(TEXT|MATH) ', l) and len(l.split(' ', 3)) == 4]
    return dict(rc=p.returncode, log=log, t=texts, all=' | '.join(texts))
# the last frame that was drawn: from the last status line on
def last(r):
    at = max([i for i, x in enumerate(r['t']) if x.startswith('Connected') or x == 'Not connected'] or [0])
    return ' | '.join(r['t'][at:])
def store(files={}):
    d = tempfile.mkdtemp()
    for n, b in files.items(): open(os.path.join(d, n), 'wb').write(b)
    return d
def csv_rows(d):
    for root, _, names in os.walk(d):
        for n in names:
            if n.lower().endswith('.csv'):
                return [l.split(',') for l in open(os.path.join(root, n), encoding='latin-1').read().split()]
    return []

ONE = dict(SIM_ECON='1.65')
THREE = dict(SIM_ECON='1.2+0.1,2.5,0.5')
# CH1 > New Sensor: name TEMP, unit the first of the list, f(x)=100x-50
MAKE = 'DOWN EXE 4 EXE ' + word('TEMP') + ' EXE DOWN EXE EXE DOWN EXE 1 0 0 MUL XTT MINUS 5 0 EXE DOWN DOWN EXE '
CSV = ' TOOLS 1 EXE EXE EXE '

r = run('')
check('nothing on the jack: it says so', 'Not connected' in r['all'] and r['rc'] == 0, r['all'])
r = run('', **ONE)
check('a box: connected, channel 1 read', 'Connected' in r['all'] and '1.65 V' in last(r), last(r))
r = run('DOWN DOWN EXE 3 DOWN EXE 3', **THREE)
check('three channels at once', all(x in r['t'] for x in ('2.5 V', '0.5 V')), last(r))
r = run('DOWN EXE 1 7 EXE', SIM_ECON='1,1.1,1.2,1.3,1.4,1.5,1.7')
check('any channel number: 7 is asked for and shown', 'CH7 Voltage' in r['t'] and '1.7 V' in r['t'], last(r))
r = run('DOWN EXE 1 4 0 0 EXE', **ONE)
check('a channel the box has no code for: said', 'CH400 Voltage' in r['t'] and 'not on the box' in r['t'], last(r))
r = run('EXE', **{})
check('Start without a box: a message', 'Not connected' in r['t'][-6:] or 'See TOOLS: Wiring' in r['all'], last(r))

d = store()
r = run(MAKE, d, **ONE)
f = open(d + '/TEMP.g4c', 'rb').read() if os.path.exists(d + '/TEMP.g4c') else b''
check('a new sensor is a file: unit and f', f.startswith(b'G4C1\nunit=\xc2\xb0C\nf=100*x-50\ne='), f)
check('... its value on the channel (100x1.65-50)', 'CH1 TEMP' in last(r) and '115 \x9cC' in last(r), last(r))
d = store()
run(MAKE + 'BACK', d, **ONE)
r = run('', d, **ONE)
check('... and after a new start', 'CH1 TEMP' in r['all'] and '115 \x9cC' in r['all'], r['all'])

d = store({'LIGHT.g4c': b'G4C1\nunit=lux\nf=200*x/2+1\n'})
r = run('DOWN EXE 5', d, **ONE)
check('a file written on a computer is picked and worked out', 'CH1 LIGHT' in last(r) and '166 lux' in last(r), last(r))

d = store({'OLD.g4c': b'not a sensor'})
r = run('DOWN EXE 5', d, **ONE)
check('a file that is no sensor: the voltage', 'CH1 Voltage' in last(r) and r['rc'] == 0, last(r))

# capture 5 samples in 2 s of a voltage rising 0.1 V a second
SET = 'DOWN DOWN DOWN DOWN 5 EXE DOWN 2 EXE UP UP UP UP UP EXE PAUSE=5000 '
d = store()
r = run(SET + CSV, d, SIM_ECON='1.2+0.1')
rows = csv_rows(d)
data = [[float(x) for x in row] for row in rows[1:]]
check('5 samples in 2 s: the times', [x[0] for x in data] == [0, 0.4, 0.8, 1.2, 1.6], rows)
check('... rising 0.04 V each', len(data) == 5 and all(abs(b[1] - a[1] - 0.04) < 0.0015 for a, b in zip(data, data[1:])), rows)
check('... CSV header', rows[:1] == [['"t(s)"', '"V"']], rows[:1])
d = store()
run(SET + 'BACK BACK', d, SIM_ECON='1.2+0.1')
r = run('', d, app='stat')
check('... and List 1 (time), List 2 (value) have them', all(x in r['t'] for x in ('t(s)', '0.4', '1.2', '1.32')), r['all'])

d = store()
r = run(SET + CSV, d, SIM_ECON='1.2+0.1', SIM_ECONBAD='4')
check('every 4th line damaged: all samples all the same', len(csv_rows(d)) == 6, csv_rows(d))

d = store()
run(MAKE + 'UP ' + 'DOWN DOWN DOWN DOWN 5 EXE DOWN 2 EXE UP UP UP UP UP EXE PAUSE=5000' + CSV, d, SIM_ECON='1.65')
rows = csv_rows(d)
check('captured through the sensor', [row[1] for row in rows[1:]] == ['115'] * 5 and rows[0][1] == '"\xb0C"' or [row[1] for row in rows[1:]] == ['115'] * 5, rows)

d = store()
r = run('DOWN DOWN EXE 3 DOWN DOWN 3 EXE DOWN 1 EXE UP UP UP UP UP EXE PAUSE=4000' + CSV, d, **THREE)
rows = csv_rows(d)
check('two channels: a column each', len(rows) == 4 and len(rows[0]) == 3 and [row[2] for row in rows[1:]] == ['2.5'] * 3, rows)

# trigger: CH1 rises to 1.5 V, from 1.2 V at 0.1 V a second
TRIG = 'DOWN DOWN DOWN DOWN 3 EXE DOWN 1 EXE DOWN EXE 2 1 DOT 5 EXE UP UP UP UP UP UP EXE '
d = store()
r = run(TRIG + 'PAUSE=1000', d, SIM_ECON='1.2+0.1')
check('trigger: waiting below the level', 'Waiting for CH1 to rise to 1.5' in r['all'], last(r))
d = store()
r = run(TRIG + 'PAUSE=6000' + CSV, d, SIM_ECON='1.2+0.1')
rows = csv_rows(d)
check('... then it starts at the level', len(rows) == 4 and abs(float(rows[1][1]) - 1.5) < 0.005, rows)

d = store()
r = run('DOWN DOWN DOWN DOWN DOWN 1 0 0 EXE UP UP UP UP UP EXE PAUSE=3000 BACK' + CSV, d, **ONE)
n = len(csv_rows(d)) - 1
check('BACK stops: what came is kept', 0 < n < 100, n)

r = run('DOWN DOWN DOWN DOWN 9 9 9 EXE DOWN 0 DOT 1 EXE UP UP UP UP UP EXE', **ONE)
check('faster than the box can: said', 'Too fast for the box' in r['all'], last(r))

r = run('DOWN DOWN DOWN DOWN DOWN DOWN DOWN DOWN EXE EXE PAUSE=1000 EXE BACK', **ONE)
check('manual capture: two samples, graphed', '(1/2)' in r['all'] or '1/2' in r['all'], last(r))

r = run('DOWN TOOLS 4', **ONE)
check('zero channel', 'CH1 Voltage | 0 V' in r['all'], last(r))

r = run('TOOLS 5', **ONE)
check('wiring help warns about 3.3 V', 'TX first: 3.3 V at most.' in r['all'], last(r))

r = run('BACK', **ONE)
check('BACK leaves', r['rc'] == 0)

r = run('', app='os', SIM_NOPART='econ')
check('without its part HOME still draws', r['rc'] == 0)
r = run('HOME CATALOG ' + word('ECON') + ' EXE', app='os', **ONE)
check('HOME search for ECON opens it', 'Start Capture' in r['all'], r['all'][-300:])
r = run('HOME CATALOG ' + word('ECON') + ' EXE', app='os', SIM_VANILLA='1', **ONE)
check('+ off: as before, not ours', 'Start Capture' not in r['all'], r['all'][-300:])

print('passed %d of %d' % (passed, total))
