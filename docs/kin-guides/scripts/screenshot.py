#!/usr/bin/env python3
"""Pictures of CG100+ screens from the simulator, in any theme. No calculator needed.

  source /Volumes/Code/cg100-plus/.work/env.sh
  python3.13 screenshot.py OUT.png THEME[,THEME...] "KEYS" ["KEYS"...]

One row per theme, one column per list of keys. "" is HOME as it opens. Start in an app with "@app KEYS".
Example:  python3.13 screenshot.py home.png "Light,Dark" "" "DOWN DOWN" "@calc 1 PLUS 2 EXE"
Set CG100_SIM to use a simulator from another folder. Needs Pillow."""
import io, os, subprocess, sys, tempfile
from PIL import Image, ImageDraw
if len(sys.argv) < 4: sys.exit(__doc__)
SIM = os.environ.get('CG100_SIM', '/Volumes/Code/cg100-plus/cgos/sim/build/sim')
if not os.environ.get('CG100_OS'): sys.exit('First run:  source /Volumes/Code/cg100-plus/.work/env.sh')
out, themes, keys = sys.argv[1], sys.argv[2].split(','), sys.argv[3:]
W, H, G = 396, 224, 8
sheet = Image.new('RGB', (W * len(keys) + G * (len(keys) - 1), H * len(themes) + G * (len(themes) - 1)), (128, 128, 128))
for y, theme in enumerate(themes):
    for x, k in enumerate(keys):
        env = {a: b for a, b in os.environ.items() if not a.startswith('SIM_')}
        app = 'os'
        if k.startswith('@'): app, _, k = k[1:].partition(' ')
        with tempfile.TemporaryDirectory() as store:
            env.update(SIM_APP=app, SIM_STORE=store, SIM_PANEL='1', SIM_THEME=theme.strip())
            r = subprocess.run([SIM] + k.split(), capture_output=True, env=env)
        if not r.stdout: sys.exit('No picture for "%s": %s' % (k, r.stderr.decode('utf-8', 'replace')[-400:]))
        sheet.paste(Image.open(io.BytesIO(r.stdout)).convert('RGB'), ((W + G) * x, (H + G) * y))
sheet = sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST)
sheet.save(out, optimize=True)
print('Saved', out, sheet.size)
