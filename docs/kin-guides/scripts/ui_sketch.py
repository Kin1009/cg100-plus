#!/usr/bin/env python3
"""Sketch CG100+ screens at real size (384 x 216), several ideas and states on one sheet.

  python3.13 ui_sketch.py OUT.png

Copy this file and change IDEAS at the bottom. The letters are a Mac font, close to CASIO's but not the same width."""
import sys
from PIL import Image, ImageDraw, ImageFont
W, H = 384, 216
PAGE, INK, BLUE, LIGHT, GREY = (248, 252, 248), (0, 0, 0), (0, 0, 255), (148, 206, 255), (130, 130, 130)
def font(size, bold=False):
    for f in (('/System/Library/Fonts/Supplemental/Arial Bold.ttf',) if bold else ()) + ('/System/Library/Fonts/Supplemental/Arial.ttf',):
        try: return ImageFont.truetype(f, size)
        except OSError: pass
    return ImageFont.load_default(size)
MENU, SMALL, TITLE, BOLD = font(15), font(11), font(21), font(11, True)

class Screen:
    def __init__(self): self.im = Image.new('RGB', (W, H), PAGE); self.d = ImageDraw.Draw(self.im); self.d.fontmode = '1'   # '1': hard pixels, as on the calculator
    def text(self, x, y, s, f=MENU, c=INK, at='l'):     # y: the middle of the line; at: l, m or r
        self.d.text((x, y), s, font=f, fill=c, anchor=at + 'm')
    def status(self, words='', right=''):
        self.d.rectangle((0, 0, W, 22), fill=INK); self.d.rectangle((3, 5, 11, 19), outline=PAGE); self.d.rectangle((5, 9, 9, 17), fill=PAGE)
        self.text(40, 11, words, c=PAGE); self.text(W - 6, 11, right, c=PAGE, at='r')
    def title(self, s): self.text(2, 35, s, TITLE, BLUE)
    def badge(self, x, y, n, lit=False):                # x, y: its middle
        self.d.ellipse((x - 7, y - 7, x + 7, y + 7), fill=PAGE if lit else INK); self.text(x, y, str(n), BOLD, INK if lit else PAGE, 'm')
    def row(self, y, h, s, n=None, on=False, value='', arrow=False, x0=0, x1=W - 5):
        c = PAGE if on else INK
        if on: self.d.rectangle((x0, y, x1, y + h - 1), fill=INK)
        if n is not None: self.badge(x0 + 12, y + h // 2, n, on)
        self.text(x0 + (26 if n is not None else 8), y + h // 2, s, c=c)
        if arrow: self.text(x1 - 8, y + h // 2, '›', TITLE, c, 'r')
        elif value: self.text(x1 - 10, y + h // 2, value, c=c, at='r')
    def popup(self, title, rows, on=0):                 # the screen behind is dimmed; five rows at most
        for y in range(23, H):
            for x in range(y % 2, W, 2): self.im.putpixel((x, y), GREY)
        n = min(5, len(rows)); top = 36; low = top + 34 + 25 * n
        self.d.rounded_rectangle((29, top, 353, low), 6, fill=PAGE, outline=INK, width=2); self.text(191, top + 17, title, at='m')
        for i, r in enumerate(rows[:5]):
            y = top + 32 + 25 * i; self.row(y, 25, r, i + 1, i == on, x0=31, x1=347)
            if i != on and i < n - 1: [self.im.putpixel((x, y + 24), INK) for x in range(33, 345, 2)]
    def card(self, x, y, w, h, s, n, on=False, pic=None):
        self.d.rounded_rectangle((x, y, x + w, y + h), 5, fill=LIGHT if on else PAGE, outline=INK if on else GREY, width=2 if on else 1)
        self.badge(x + 12, y + 12, n); self.text(x + w // 2, y + h - 9, s, SMALL, at='m')
        if pic: pic(self.d, x + w // 2 - 12, y + 6)      # a picture about 24 x 20, its corner given
    def keys(self, *pairs):                             # keys(('EXE', 'Open'), ...)
        self.d.rectangle((0, 193, W, H), fill=INK); x = 6
        for k, what in pairs:
            w = int(SMALL.getlength(k)) + 8; self.d.rounded_rectangle((x, 197, x + w, 211), 3, outline=PAGE); self.text(x + w // 2, 204, k, SMALL, PAGE, 'm')
            self.text(x + w + 5, 204, what, c=PAGE); x += w + 15 + int(MENU.getlength(what))
    def tabs(self, names, on=0):
        self.d.rectangle((0, 193, W, H), fill=INK); w = (W - 50) // len(names)
        for i, s in enumerate(names):
            if i == on: self.d.rectangle((26 + w * i, 193, 26 + w * (i + 1), 213), fill=PAGE)
            self.text(26 + w * i + w // 2, 204, s, c=INK if i == on else PAGE, at='m')

def bars(d, x, y):
    for i, h in enumerate((6, 11, 17)): d.rectangle((x + 8 * i, y + 18 - h, x + 8 * i + 5, y + 18), fill=INK)

# ---- the ideas: a name, and its states. Change these ----
def list_open():
    s = Screen(); s.status('Savings'); s.title('Savings')
    for i, t in enumerate(('How much will I have?', 'How long will it take?', 'What rate do I need?')): s.row(48 + 48 * i, 48, t, i + 1, i == 0, arrow=True)
    s.tabs(('Question', 'Answer')); return s
def list_tools():
    s = list_open(); s.popup('Tools', ('Delete', 'Copy Answer', 'Show Working'), 2); return s
def cards_open():
    s = Screen(); s.status('Savings')
    for i, t in enumerate(('End amount', 'Time', 'Rate', 'Payment', 'Start amount', 'Compare')): s.card(6 + 125 * (i % 3), 27 + 48 * (i // 3), 121, 44, t, i + 1, i == 0, bars)
    s.text(9, 140, 'How much you have at the end'); s.keys(('EXE', 'Open'), ('1-6', 'Open that one')); return s
def cards_form():
    s = Screen(); s.status('End amount')
    for i, (a, b) in enumerate((('Start amount', '2000'), ('Interest per year', '3 %'), ('Years', '4'))): s.row(27 + 25 * i, 25, a, i + 1, i == 2, b)
    s.d.rounded_rectangle((5, 112, 378, 146), 5, fill=LIGHT, outline=INK, width=2); s.text(14, 129, 'End amount'); s.text(368, 129, '2251.02', TITLE, at='r')
    s.keys(('EXE', 'Next'), ('TOOLS', 'More')); return s
IDEAS = [('1  List with tabs', [('opens', list_open), ('TOOLS', list_tools)]), ('2  Cards', [('opens', cards_open), ('answer', cards_form)])]

if __name__ == '__main__':
    if len(sys.argv) != 2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
    K = 2; cols = max(len(st) for _, st in IDEAS); cw, ch = W * K + 16, H * K + 40
    sheet = Image.new('RGB', (cw * cols + 16, ch * len(IDEAS) + 16), (232, 232, 238)); d = ImageDraw.Draw(sheet)
    for r, (name, states) in enumerate(IDEAS):
        for c, (state, make) in enumerate(states):
            x, y = 16 + cw * c, 12 + ch * r; d.text((x, y), '%s: %s' % (name, state), font=font(17, True), fill=INK)
            sheet.paste(make().im.resize((W * K, H * K), Image.NEAREST), (x, y + 26))
    sheet.save(sys.argv[1]); print('Saved', sys.argv[1], sheet.size)
