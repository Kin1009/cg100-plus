#!/usr/bin/env python3
"""v210work: complete Working. The sums a teacher sets every day, their lines written before the code (v210working_table.txt).

    tests/v210workingtest.py [-v] [word ...]        only the sums with that word in them"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)))
SIM = os.environ.get('SIM', '../sim/build/sim')
VERB = '-v' in sys.argv
ONLY = [a for a in sys.argv[1:] if not a.startswith('-')]
sys.path.insert(0, '.')
from v210worklib import rows_of, norm

def table():
    out = []
    for l in open('v210working_table.txt', encoding='utf-8'):
        l = l.rstrip('\n')
        if l.startswith('> '): out.append((l[2:], []))
        elif l.strip() and not l.startswith('#'): out[-1][1].append(l)
    return out

def main():
    jobs = [j for j in table() if not ONLY or any(w in j[0] for w in ONLY)]
    good = 0
    with ThreadPoolExecutor(8) as ex: res = list(ex.map(lambda j: rows_of(j[0]), jobs))
    for (cmd, want), got in zip(jobs, res):
        ok = [norm(w) for w in want] == [norm(g) for g in got]
        good += ok
        if not ok or VERB:
            print(('ok   ' if ok else 'FAIL ') + cmd)
            if not ok:
                for i in range(max(len(want), len(got))):
                    w, g = want[i] if i < len(want) else '-', got[i] if i < len(got) else '-'
                    if norm(w) != norm(g): print('     want %s\n     got  %s' % (w, g))
    print('passed %d of %d' % (good, len(jobs)))
    return good != len(jobs)
if __name__ == '__main__': sys.exit(main())
