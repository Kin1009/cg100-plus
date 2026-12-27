#!/usr/bin/env python3
"""The contrast of two colours (WCAG):  python3.13 contrast.py TEXT BACKGROUND   such as  E8EAED 121418"""
import sys
if len(sys.argv) != 3: sys.exit(__doc__)
def lum(h):
    h = h.lstrip('#'); v = [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
    v = [x / 12.92 if x <= .04045 else ((x + .055) / 1.055) ** 2.4 for x in v]; return .2126 * v[0] + .7152 * v[1] + .0722 * v[2]
a, b = sorted((lum(sys.argv[1]), lum(sys.argv[2]))); c = (b + .05) / (a + .05)
print('%.2f' % c, '- good for any text' if c >= 7 else '- fine for text' if c >= 4.5 else '- only for logos and graph lines' if c >= 3 else '- too weak')
