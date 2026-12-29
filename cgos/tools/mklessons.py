#!/usr/bin/env python3
"""The lessons of Show Me (docs/LESSONS.md): cgos/lessons/*.txt -> src/showme_lessons.inc and src/showme_forms.inc.

    mklessons.py            writes both; a mistake in a lesson is said with its file and line, and nothing is written
    mklessons.py --json     prints all of them, keys worked out, for another player (the browser version)
    mklessons.py --check    only says whether they are what the lessons give (tests/v210showtest.py)

read() is the format's reader: the tests use it too, and so can the browser version."""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
FOLDER = os.path.join(HERE, '../lessons')
SRC = os.path.join(HERE, '../src')
NAMES = set('''ON HOME PREVTAB UP NEXTTAB PGUP SETTINGS BACK LEFT OK RIGHT PGDOWN SHIFT ALPHA VARIABLE DOWN CATALOG TOOLS DEL DIV COMMA EXP10
FORMAT EXE XTT FRAC SQRT POW SQUARE EXP SIN COS TAN LPAR RPAR MUL PLUS MINUS'''.split())
# what isn't ASCII, in Casio's codes
CODES = {'²': b'\xe5\xc2', '³': b'\xe5\xc3', '×': b'\xa9', '÷': b'\xb9', '√': b'\x86', '°': b'\x9c', 'π': b'\xe6\x4f', 'μ': b'\xe6\x4b', 'σ': b'\xe6\x51',
         'θ': b'\xe6\x47', 'α': b'\xe6\x40', 'β': b'\xe6\x41', 'γ': b'\xe6\x42', 'δ': b'\xe6\x43', 'λ': b'\xe6\x4a', 'ρ': b'\xe6\x50', 'Σ': b'\xe5\x51', '≤': b'\x10', '≥': b'\x12', '≠': b'\x11', '±': b'\xe5\xbe'}
CAPTION, ASK, ASKS, TITLE = 38, 44, 4, 21          # letters; lines
FIELDS = {'title', 'find', 'form', 'ask', 'see', 'keys'}


def apps():
    """apps.c's names, in its order: HOME:Name is the key that opens it, whatever the country's HOME has where"""
    t = open(os.path.join(SRC, 'apps.c'), encoding='latin-1').read()
    return re.findall(r'"([^"]+)"', t[t.index('app_names[APP_COUNT] = {'):].split('};')[0])


class Wrong(Exception):
    pass


def casio(s, where=''):
    out = b''
    for c in s:
        if ord(c) < 127:
            out += c.encode()
        elif c in CODES:
            out += CODES[c]
        else:
            raise Wrong('%s: no Casio code for %r (CODES in tools/mklessons.py)' % (where, c))
    return out


def literal(b):
    out, after = '"', False
    for c in b:
        ch = chr(c)
        if c < 32 or c > 126:
            out += '\\n' if c == 10 else '\\x%02x' % c
            after = c != 10
            continue
        if after and ch in '0123456789abcdefABCDEF':
            out += '" "'
        out += '\\' + ch if ch in '"\\' else ch
        after = False
    return out + '"'


def typed(s, where):
    """[x^3-3x]: the keys that type it"""
    out, i = [], 0
    word = {'sin': 'SIN', 'cos': 'COS', 'tan': 'TAN', 'ln': 'SHIFT EXP', 'pi': 'SHIFT 7'}
    one = {'x': 'XTT', '+': 'PLUS', '-': 'MINUS', '*': 'MUL', '/': 'DIV', '(': 'LPAR', ')': 'RPAR', '=': 'SHIFT LPAR', ',': 'COMMA', '²': 'SQUARE', '>': 'SHIFT MUL', '<': 'SHIFT DIV'}
    while i < len(s):
        w = next((w for w in word if s.startswith(w, i)), None)
        if w:
            out.append(word[w]); i += len(w); continue
        m = re.match(r'e\^\(([^()]*)\)|e\^(-?\w+)', s[i:])
        if m:
            out += ['EXP', typed(m[1] or m[2], where), 'RIGHT']; i += len(m[0]); continue
        m = re.match(r'\^\(([^()]*)\)|\^(-?\w)', s[i:])
        if m:
            out += ['POW', typed(m[1] or m[2], where), 'RIGHT']; i += len(m[0]); continue
        m = re.match(r'sqrt\(([^()]*)\)', s[i:])
        if m:
            out += ['SQRT', typed(m[1], where), 'RIGHT']; i += len(m[0]); continue
        m = re.match(r'[0-9.]+', s[i:])
        if m:
            out.append(m[0]); i += len(m[0]); continue
        c = s[i]
        i += 1
        if c == ' ':
            continue
        if c in one:
            out.append(one[c])
        elif re.match(r'[A-Za-z]', c):
            out.append("'" + c.lower())
        else:
            raise Wrong('%s: [%s]: no key for %r' % (where, s, c))
    return ' '.join(out)


def pressed(keys, where):
    """a step's keys as the player reads them; a mistake is said"""
    keys = re.sub(r'\[([^]]*)\]', lambda m: typed(m[1], where), keys)
    m = re.match(r'HOME:(\S+)', keys)
    if m:
        if m[1].replace('-', ' ') not in apps():
            raise Wrong('%s: no app is called %s' % (where, m[1]))
        keys = ('#%d' % apps().index(m[1].replace('-', ' ')) + keys[m.end():]).strip()
    for k in keys.split():
        if re.fullmatch(r'#\d+', k):
            continue
        m = re.fullmatch(r'([A-Z][A-Z0-9]*)(\*[1-9]\d?)?', k)
        if not (m and m[1] in NAMES or re.fullmatch(r'[0-9.]+|["\'][A-Za-z0-9.-]+', k)):
            raise Wrong('%s: %s is no key' % (where, k))
    return keys


def read(path):
    """{name, title, find, form, ask: [lines], see: [texts], steps: [(keys, caption)]}: keys as the player reads them. A question type's
    (form:) has keys: instead of steps: one step without a caption (the form's rows say themselves what they take)"""
    name = os.path.basename(path)[:-4]
    got = {'name': name, 'title': '', 'find': '', 'form': '', 'ask': [], 'see': [], 'keys': [], 'steps': []}
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        where, line = '%s.txt:%d' % (name, n), line.rstrip()
        if not line or line[0] == '#':
            continue
        m = re.match(r'(\w+): *(.+)', line)
        if '|' in line and not (m and m[1] in FIELDS and not got['steps']):
            keys, says = (x.strip() for x in line.split('|', 1))
            keys = pressed(keys, where)
            if not says or len(says) > CAPTION:
                raise Wrong('%s: a step has 1 to %d letters to say, this one %d' % (where, CAPTION, len(says)))
            casio(says, where)
            got['steps'].append((keys, says))
            continue
        if not m or m[1] not in FIELDS or got['steps']:
            raise Wrong('%s: neither a step (keys | text) nor one of %s before the steps' % (where, ', '.join(sorted(FIELDS))))
        if m[1] == 'keys':
            got['keys'].append(pressed(m[2], where))
            continue
        if m[1] != 'see':
            casio(m[2], where)
        if isinstance(got[m[1]], list):
            got[m[1]].append(m[2])
        elif got[m[1]]:
            raise Wrong('%s: %s: twice' % (where, m[1]))
        else:
            got[m[1]] = m[2]
    if got['form']:
        if got['steps'] or not got['keys']:
            raise Wrong('%s.txt: a question type has keys:, no steps' % name)
        got['steps'] = [(' '.join(got['keys']), '')]
    elif got['keys']:
        raise Wrong('%s.txt: keys: is for a question type (form:)' % name)
    elif not got['steps'] or got['steps'][-1][0]:
        raise Wrong('%s.txt: the last step is the answer: no keys, only text' % name)
    if not got['see']:
        raise Wrong('%s.txt: no see: (what the last screen has to show)' % name)
    if not 1 <= len(got['ask']) <= ASKS or max(map(len, got['ask'])) > ASK:
        raise Wrong('%s.txt: ask: 1 to %d lines of up to %d letters' % (name, ASKS, ASK))
    if bool(got['form']) == bool(got['title'] and got['find']):
        raise Wrong('%s.txt: title: and find:, or form:' % name)
    if len(got["title"]) > TITLE:
        raise Wrong("%s.txt: title: up to %d letters" % (name, TITLE))
    if got['form'] and not re.fullmatch(r'XS_[A-Z0-9]+', got['form']):
        raise Wrong('%s.txt: form: a type of src/x_solve.h, XS_...' % name)
    return got


def lessons():
    """all of them: those from HOME in their files' order, then the question types'"""
    every = [read(p) for p in sorted(glob.glob(FOLDER + '/*.txt') + glob.glob(FOLDER + '/*/*.txt'))]
    return [l for l in every if not l['form']] + [l for l in every if l['form']]


def made():
    ls, says = lessons(), {}
    def keys(l):
        return ' '.join((('{%d} ' % says.setdefault(t, len(says)) if t else '') + k).strip() for k, t in l['steps'])
    rows = [(l, keys(l)) for l in ls]
    top = '/* Made by tools/mklessons.py from cgos/lessons/: change those (docs/LESSONS.md) */\n'
    out = top + '#define NO_WORDS(t) t              /* not for the translators (tools/langlist.py): keys, words to search by, an exam question */\n' + 'static lesson_t const show_lessons[] = {\n'
    for l, k in rows:
        if not l['form']:
            out += '    { %s, NO_WORDS("%s"),\n        %s,\n        NO_WORDS(%s) },\n' % (literal(casio(l['title'])), l['find'], literal(b'\n'.join(map(casio, l['ask']))), literal(k.encode()))
    out += '};\nstatic form_lesson_t const show_form_lessons[] = {      /* (showme_forms.inc: whose) */\n' + ('' if any(l['form'] for l in ls) else '    { NULL, NULL },\n')
    for l, k in rows:
        if l['form']:
            out += '    { NO_WORDS(%s),\n        NO_WORDS(%s) },\n' % (literal(b'\n'.join(map(casio, l['ask']))), literal(k.encode()))
    out += '};\nstatic char const *const show_says[] = {\n' + ''.join('    %s,\n' % literal(casio(t)) for t in says) + '};\n'
    forms = [l['form'] for l, _ in rows if l['form']]
    if len(set(forms)) != len(forms):
        raise Wrong('two lessons of one form: %s' % ', '.join(sorted({f for f in forms if forms.count(f) > 1})))
    core = top + ''.join('    %s,\n' % f for f in forms)
    return {'showme_lessons.inc': out, 'showme_forms.inc': core}


def main():
    try:
        new = made()
    except Wrong as w:
        sys.exit(str(w))
    if '--json' in sys.argv:
        import json
        app = lambda k: re.sub(r'^#(\d+)', lambda m: 'HOME:' + apps()[int(m[1])].replace(' ', '-'), k)
        print(json.dumps([dict(l, steps=[(app(k), t) for k, t in l['steps']], keys=[]) for l in lessons()], ensure_ascii=False, indent=1))
        return
    bad = []
    for f, t in new.items():
        p = os.path.join(SRC, f)
        if not os.path.exists(p) or open(p).read() != t:
            bad.append(f)
            if '--check' not in sys.argv:
                open(p, 'w').write(t)
    if '--check' in sys.argv and bad:
        sys.exit('not what cgos/lessons/ gives (run tools/mklessons.py): ' + ' '.join(bad))
    print('%d lessons%s' % (len(lessons()), '' if '--check' in sys.argv else ': ' + (' '.join(bad) or 'nothing new')))


if __name__ == '__main__':
    main()
