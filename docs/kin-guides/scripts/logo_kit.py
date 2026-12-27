#!/usr/bin/env python3
"""Draw logos in CASIO's style for CG100+. Needs only Pillow:  python3.13 -m pip install Pillow

  python3.13 logo_kit.py OUTFOLDER          draws the examples at the bottom of this file
  python3.13 logo_kit.py --check FILE.png   checks a finished logo

For each logo it saves  NAME.png  (the real file: normal picture on top, selected one below)
and  NAME-preview.png  (4 times bigger, in seven themes).

A colour is given by its JOB, never as a number, so the selected and themed versions come out right:
  ink   axes, outlines and letters             (black, white when selected)
  navy  HOME icons only: outlines and solids   (navy, white when selected)
  blue / blue_fill       main line and its light inside     (they swap when selected)
  orange / orange_fill   second line and its light inside   (they swap when selected)
  yellow_fill            an area
  spot / spot_yellow     a small solid mark: a dot, arrow or letter (does not change)
  page                   the background"""
import math, os, re, sys
from PIL import Image, ImageDraw

NORMAL = dict(page='F8FCF8', ink='000000', navy='082880', blue='006DEE', blue_fill='9CD2FF',
              orange='F05400', orange_fill='FFC39C', yellow_fill='FFE29C', spot='F05400', spot_yellow='F8A418')
SELECTED = dict(page='000000', ink='F8FCF8', navy='F8FCF8', blue='9CD2FF', blue_fill='006DEE',
                orange='FFC39C', orange_fill='F05400', yellow_fill='F8A418', spot='F05400', spot_yellow='F8A418')
hexrgb = lambda h: tuple(int(h[i:i + 2], 16) for i in (0, 2, 4))
Q = 8           # drawn 8 times bigger, then made small: smooth edges

class Logo:
    def __init__(self, name, w=84, h=48): self.name, self.w, self.h, self.layers = name, w, h, []
    def _smooth(self, job, draw):
        m = Image.new('L', (self.w * Q, self.h * Q)); draw(ImageDraw.Draw(m))
        self.layers.append((m.resize((self.w, self.h), Image.BOX), job))
    # shapes: x to the right, y DOWN, in calculator pixels
    def box(self, x0, y0, x1, y1, job):
        """sharp rectangle, both ends included: axes, bars, frames"""
        m = Image.new('L', (self.w, self.h)); ImageDraw.Draw(m).rectangle((x0, y0, x1, y1), fill=255); self.layers.append((m, job))
    def round_box(self, x0, y0, x1, y1, r, job):
        self._smooth(job, lambda d: d.rounded_rectangle((x0 * Q, y0 * Q, x1 * Q - 1, y1 * Q - 1), r * Q, fill=255))
    def line(self, pts, job, w=2.6):
        def f(d):
            p = [(x * Q, y * Q) for x, y in pts]; h = w * Q / 2
            d.line(p, fill=255, width=round(w * Q))
            for x, y in p: d.ellipse((x - h, y - h, x + h, y + h), fill=255)
        self._smooth(job, f)
    def area(self, pts, job): self._smooth(job, lambda d: d.polygon([(x * Q, y * Q) for x, y in pts], fill=255))
    def dot(self, x, y, r, job): self._smooth(job, lambda d: d.ellipse(((x - r) * Q, (y - r) * Q, (x + r) * Q, (y + r) * Q), fill=255))
    def arrow(self, x0, y0, x1, y1, job, w=2.6, head=6.5):
        n = math.hypot(x1 - x0, y1 - y0); ux, uy = (x1 - x0) / n, (y1 - y0) / n; bx, by = x1 - ux * head, y1 - uy * head
        self.line([(x0, y0), (bx, by)], job, w)
        self.area([(x1, y1), (bx - uy * head * .55, by + ux * head * .55), (bx + uy * head * .55, by - ux * head * .55)], job)
    def curve(self, f, a, b, job, w=2.6, n=120): self.line([(a + (b - a) * i / n, f(a + (b - a) * i / n)) for i in range(n + 1)], job, w)
    def under(self, f, a, b, base, job, n=120):
        self.area([(a, base)] + [(a + (b - a) * i / n, f(a + (b - a) * i / n)) for i in range(n + 1)] + [(b, base)], job)
    def axes(self, x0=14, x1=75, top=8, base=38):
        """CASIO's 2 px axes. Draw them last, so they stay clean on top"""
        self.box(x0, base, x1, base + 1, 'ink'); self.box(x0, top, x0 + 1, base + 1, 'ink')
    def render(self, selected=False):
        col = SELECTED if selected else NORMAL
        im = Image.new('RGB', (self.w, self.h), hexrgb(col['page']))
        for m, job in self.layers: im.paste(Image.new('RGB', im.size, hexrgb(col[job])), (0, 0), m)
        return im
    def asset(self):
        im = Image.new('RGB', (self.w, self.h * 2)); im.paste(self.render(False), (0, 0)); im.paste(self.render(True), (0, self.h)); return im

# ---- how CG100+ recolours a picture (the same sums as recolour() in cgos/src/theme.c) ----
CGOS = os.environ.get('CGOS_SRC', '/Volumes/Code/cg100-plus/.work/combo/cgos/src')
def themes():
    t = open(CGOS + '/theme.c').read(); t = t[t.index('palette_t const palettes[] = {'):]
    pal = [(m[1], [int(x, 16) for x in re.findall(r'0x([0-9A-Fa-f]{6})', m[2])]) for m in re.finditer(r'\n    PALX?\("([^"]+)",([^\n]*)\)', t)]
    ic = [[[int(v, 16) for v in re.findall(r'0x[0-9A-F]{4}', g)] for g in re.findall(r'\{([^{}]+)\}', l)]
          for l in open(CGOS + '/icon_cols.h') if l.startswith('    { {')]
    return {n: (p, ic[k]) for k, (n, p) in enumerate(pal)}
def c8(h): return exp((((h >> 19) & 31) << 11) | (((h >> 10) & 63) << 5) | ((h >> 3) & 31))
def exp(c):
    r, g, b = (c >> 11) << 3, ((c >> 5) & 63) << 2, (c & 31) << 3; return [r | r >> 5, g | g >> 6, b | b >> 5]
def div255(x): x += 128; return (x + (x >> 8)) >> 8
def tdiv(a, b): return int(a / b)       # C rounds towards 0
def hsv(v):
    r, g, b = v; mx, mn = max(v), min(v); d = mx - mn; s = 255 * d // mx if mx else 0
    if not d: return 0, s, mx
    H = tdiv(60 * (g - b), d) if mx == r else 120 + tdiv(60 * (b - r), d) if mx == g else 240 + tdiv(60 * (r - g), d)
    return (H + 360 if H < 0 else H), s, mx
def unhsv(h, s, v):
    h %= 360; i, f = h // 60, h % 60
    p, q, t = v * (255 - s) // 255, v * (255 - s * f // 60) // 255, v * (255 - s * (60 - f) // 60) // 255
    return [[v, t, p], [q, v, p], [p, v, t], [p, q, v], [t, p, v], [v, p, q]][i]
def recolour(c, W, K, ic, lit):
    r, g, b = v = exp((c[0] >> 3) << 11 | (c[1] >> 2) << 5 | c[2] >> 3); mx, mn = max(v), min(v); p, w, k = mx - mn, mn, 255 - mx
    if p < 24 and not (lit and p > 8 and p * 6 > mx):
        w += p >> 1; return tuple(div255(W[i] * w + K[i] * (255 - w)) for i in range(3))
    H, _, _ = hsv(v); f = 1 if H >= 300 or H < 32 else 2 if H < 150 else 0; d = H - (215, 22, 40)[f]
    d = d - 360 if d > 180 else d + 360 if d < -180 else d
    d = 30 if d > 44 else -30 if d < -44 else d - 8 if d > 8 else d + 8 if d < -8 else 0
    if lit:
        C = exp(ic[2][f])
        if not f or mx >= 200: w = (w - 155) * 255 // 100 if w > 155 else 0
        k = (k - 16) * 255 // 239 if k > 16 else 0; rel = mn * 255 // mx
        if not f and rel < 150:
            near = (150 - rel) * 88 // 150
            if K[0] > K[2] + 60 and K[1] > 60 and (C[1] > K[1]) == (W[1] > K[1]): w += near * max(0, 255 - w - k) // 255
            else: k += near * (255 - k) // 255
        if w + k > 255: k = 255 - w
    else:
        A, N, t = exp(ic[0][f]), exp(ic[1][f]), 512 * k // (p + k)
        C = [A[i] + tdiv((N[i] - A[i]) * t, 256) if t <= 256 else N[i] + tdiv((K[i] - N[i]) * (t - 256), 256) for i in range(3)]
        k = 0; w = w if w > 96 else (w - 8) * 96 // 88 if w > 8 else 0
    if d: h2, s2, v2 = hsv(C); C = unhsv(h2 + d, s2, v2)
    return tuple(div255(C[i] * (255 - w - k) + W[i] * w + K[i] * k) for i in range(3))
def themed(im, theme, lit):
    if theme == 'Light': return im
    p, ic = themes()[theme]; W, K = (c8(p[5]), c8(p[4])) if lit else (c8(p[0]), c8(p[1])); seen = {}
    out = Image.new('RGB', im.size); a, o = im.load(), out.load()
    for y in range(im.height):
        for x in range(im.width):
            c = a[x, y]
            if c not in seen: seen[c] = recolour(c, W, K, ic, lit)
            o[x, y] = seen[c]
    return out
SHOW = ('Light', 'Dark', 'Sunset', 'Forest', 'Femboy', 'Mono', 'High Contrast Dark')
def preview(asset, k=4):
    w, h = asset.width, asset.height // 2; top, low = asset.crop((0, 0, w, h)), asset.crop((0, h, w, 2 * h))
    show = SHOW if os.path.exists(CGOS + '/theme.c') else SHOW[:1]
    S = Image.new('RGB', ((w * k + 8) * len(show) + 8, 2 * h * k + 40), (232, 232, 238)); d = ImageDraw.Draw(S)
    for i, t in enumerate(show):
        x = 8 + i * (w * k + 8); d.text((x, 8), t, fill=(0, 0, 0))
        S.paste(themed(top, t, False).resize((w * k, h * k), 0), (x, 28)); S.paste(themed(low, t, True).resize((w * k, h * k), 0), (x, 28 + h * k))
    return S

# ---- the checks ----
TAGGED = {0x001F, 0xF800, 0x07E0, 0xF81F, 0x07FF, 0xFFE0, 0x8410, 0x7412, 0x967F}    # theme.c treats these as graph colours and greys
def check(asset):
    bad = []; w, h = asset.width, asset.height // 2; px = asset.convert('RGB').load()
    if asset.height % 2: bad.append('the height is odd: it must be the normal picture over the selected one')
    if (w, h) not in ((84, 48), (72, 48), (24, 32), (64, 24)): bad.append('%d x %d is not a size in use: 84x48, 72x48, 24x32, 64x24' % (w, h))
    n = {}
    for y in range(2 * h):
        for x in range(w):
            r, g, b = px[x, y]; c = (r >> 3) << 11 | (g >> 2) << 5 | b >> 3
            if c in TAGGED: n[c] = n.get(c, 0) + 1
    for c, m in n.items(): bad.append('%d pixels are the reserved colour %04X: change them a little' % (m, c))
    for y0, page, nm in ((0, NORMAL['page'], 'normal'), (h, SELECTED['page'], 'selected')):
        if any(sum(abs(a - b) for a, b in zip(px[x, y0 + y], hexrgb(page))) > 24 for x, y in ((0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1))):
            bad.append('the corners of the %s picture are not the page colour %s (fine only if the drawing reaches them)' % (nm, page))
    return bad

# ---- examples: copy one and change it ----
def area_under():
    c = Logo('example-area-under'); f = lambda x: 38 - 27 * math.sin(math.pi * (x - 16) / 58)
    c.under(f, 28, 60, 38, 'yellow_fill'); c.curve(f, 18, 72, 'blue')               # fill first, then its line
    c.box(27, 19, 28, 39, 'ink'); c.box(60, 20, 61, 39, 'ink'); c.axes(); return c    # axes last
def max_min():
    c = Logo('example-turning-points'); f = lambda x: 23 - 12 * math.sin((x - 18) / 54 * 2 * math.pi)
    c.curve(f, 18, 73, 'blue'); c.axes(); c.dot(31.5, 11, 3.2, 'spot'); c.dot(58.5, 35, 3.2, 'spot'); return c
def bars():
    c = Logo('example-bars', 72)
    for i, h in enumerate((10, 24, 29, 16, 7)):
        x = 10 + 11 * i; c.box(x, 38 - h, x + 8, 37, 'blue'); c.box(x + 2, 40 - h, x + 6, 37, 'blue_fill')
    c.box(5, 38, 66, 39, 'ink'); return c
def home_note():
    c = Logo('example-home-icon', 24, 32)       # HOME: navy outline, blue lines, one orange touch
    c.box(0, 0, 23, 31, 'navy'); c.box(2, 2, 21, 29, 'page')
    for y, x1, job in ((8, 18, 'blue'), (15, 18, 'blue'), (22, 12, 'spot')): c.box(5, y, x1, y + 2, job)
    return c

if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--check':
        bad = check(Image.open(sys.argv[2]).convert('RGB')); print('\n'.join('- ' + b for b in bad) or 'OK'); sys.exit(bool(bad))
    if len(sys.argv) != 2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
    os.makedirs(sys.argv[1], exist_ok=True)
    for make in (area_under, max_min, bars, home_note):
        c = make(); a = c.asset(); f = os.path.join(sys.argv[1], c.name); a.save(f + '.png'); preview(a).save(f + '-preview.png')
        print(c.name, 'OK' if not check(a) else check(a))
