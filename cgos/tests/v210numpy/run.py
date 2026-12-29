# V210NUMPY: every line of cases.txt, in the calculator's Python and in a PC's with the real numpy (v210numpytest.py): what it prints
import numpy as np
try:
    np.set_printoptions(legacy='1.25')      # (numbers without np.float64( ) round them: the calculator's are Python's own)
except (TypeError, AttributeError):
    pass
for line in open('cases.txt'):
    line = line.strip()
    if not line or line[0] == '#':
        continue
    print('>>>', line)
    k = line.rfind('; ')
    g = {'np': np}
    try:
        if k > 0:
            exec(line[:k], g)
        print(eval(line[k + 2 if k > 0 else 0:], g))
    except Exception as e:
        print(type(e).__name__ + ':', e)
