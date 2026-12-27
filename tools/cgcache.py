#!/usr/bin/env python3
"""What the builds of every checkout on this computer share: one place, whatever $HOME is (a build with a HOME of its own used to
start with an empty cache).
    $CG_CACHE, else ~/Library/Caches/cg100 (macOS), ~/.cache/cg100: ~ is the user's real home folder, not $HOME
        pack/     what lib/coldlink.py and cgos/tools/deflate.py packed, under the hash of all that goes in
        lto/      a copy of each add-in's build-cg/lto, for the first link in a new folder
        slots/    how many builds and suites go at a time, all checkouts together
CG_NO_CACHE=1: nothing of pack/ and lto/ is read or written.

    eval "$(tools/cgcache.py env)"          ccache's folder and settings: the user's own, for a build whose $HOME is another
    tools/cgcache.py seed ADDIN DIR         fills an empty build-cg/lto
    tools/cgcache.py save ADDIN DIR         ... and keeps this one for the next folder
    tools/cgcache.py run KIND N COMMAND...  waits for one of N places, and is COMMAND from there on
    tools/cgcache.py stat                   what is there"""
import contextlib, fcntl, hashlib, os, pwd, shlex, shutil, subprocess, sys, tempfile, time
MAC = sys.platform == 'darwin'
KEEP = 2000                     # packed blocks of a kind: the ones used last stay


def home(): return pwd.getpwuid(os.getuid()).pw_dir
def root(): return os.environ.get('CG_CACHE') or os.path.join(home(), 'Library/Caches/cg100' if MAC else '.cache/cg100')
def off(): return bool(os.environ.get('CG_NO_CACHE'))


def cached(kind, parts, make):
    """make()'s bytes, or those it gave before for the same parts (bytes: everything that decides what comes out). The bytes are kept with
    their own hash: a file that is cut off or damaged counts as not there. A cache that can't be written is no error"""
    if off(): return make()
    h = hashlib.sha256()
    for p in parts: h.update(len(p).to_bytes(8, 'big') + p)
    d = os.path.join(root(), 'pack', kind)
    path = os.path.join(d, h.hexdigest())
    try:
        with open(path, 'rb') as f: b = f.read()
        if hashlib.sha256(b[32:]).digest() == b[:32]:
            os.utime(path)
            return b[32:]
    except OSError: pass
    out = make()
    try:
        os.makedirs(d, exist_ok=True)
        fd, tmp = tempfile.mkstemp(dir=d, prefix='.new-')
        with os.fdopen(fd, 'wb') as f: f.write(hashlib.sha256(out).digest() + out)
        os.replace(tmp, path)                                   # (two builds at once: the same bytes)
        prune(d)
    except OSError: pass
    return out


def prune(d):
    a = []
    for e in os.scandir(d):
        with contextlib.suppress(OSError): a.append((e.stat().st_mtime, e.path))
    for _, p in sorted(a)[:-KEEP]:
        with contextlib.suppress(OSError): os.remove(p)


def program(path):
    """a program as part of a key: another version may pack otherwise"""
    with open(os.path.realpath(path), 'rb') as f: return hashlib.sha256(f.read()).digest()


# ---- GCC's cache of link-time compiled parts. It compares the code itself, so a copy from another folder can only save time; a copy, not one
# folder for all, because coldlink.py goes by the names of the files in it, and links that share it would number them for each other
def clone(a, b):
    if not MAC or subprocess.run(['cp', '-Rc', a, b], stderr=subprocess.DEVNULL).returncode:       # (-c: takes no room and no time on one disk)
        shutil.rmtree(b, ignore_errors=True)
        shutil.copytree(a, b)


@contextlib.contextmanager
def lto_lock(how):
    os.makedirs(root() + '/lto', exist_ok=True)
    with open(root() + '/lto/.lock', 'w') as f:
        fcntl.flock(f, how)
        yield


def seed(name, to):
    kept = '%s/lto/%s' % (root(), name)
    if off() or os.path.exists(to + '/cachedata') or not os.path.exists(kept + '/cachedata'): return
    with lto_lock(fcntl.LOCK_SH):
        shutil.rmtree(to, ignore_errors=True)
        clone(kept, to)
        if os.path.exists(kept + '.unit'): shutil.copy(kept + '.unit', os.path.dirname(to) + '/cold_unit.txt')      # (else coldlink.py links once more to find it)


def save(name, frm):
    if off() or not os.path.exists(frm + '/cachedata'): return
    kept = '%s/lto/%s' % (root(), name)
    try:
        if os.path.getmtime(kept + '/cachedata') >= os.path.getmtime(frm + '/cachedata'): return
    except OSError: pass
    with lto_lock(fcntl.LOCK_EX):
        new, old = kept + '.new', kept + '.old'
        for d in (new, old): shutil.rmtree(d, ignore_errors=True)
        clone(frm, new)
        if os.path.exists(kept): os.rename(kept, old)
        os.rename(new, kept)
        unit = os.path.dirname(frm) + '/cold_unit.txt'
        if os.path.exists(unit): shutil.copy(unit, kept + '.unit')
        shutil.rmtree(old, ignore_errors=True)


# ---- places
def slot(kind, n):
    """one of n places, locked on a file (the lock goes when whoever has it ends, however it ends). A place inside a place is free, or a suite
    that builds would wait for itself (CG_SLOT, in the environment of whatever runs in one)"""
    if os.environ.get('CG_SLOT') or n <= 0: return None
    d = root() + '/slots'
    try: os.makedirs(d, exist_ok=True)
    except OSError: return None
    t, told = time.time(), False
    while True:
        for i in range(n):
            f = os.open('%s/%s.%d' % (d, kind, i), os.O_RDWR | os.O_CREAT, 0o666)
            try:
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
                return f
            except BlockingIOError: os.close(f)
        if not told and time.time() - t > 2:
            told = True
            print('waiting: %d at a time, and other checkouts have them (%s)' % (n, kind), file=sys.stderr, flush=True)
        time.sleep(.3)


def env():
    """the user's ccache for a build with another $HOME. Its own CCACHE_DIR stays"""
    if os.environ.get('CCACHE_DIR') or os.path.realpath(os.environ.get('HOME', '')) == os.path.realpath(home()): return ''
    d = os.path.join(home(), 'Library/Caches/ccache' if MAC else '.cache/ccache')
    c = os.path.join(home(), 'Library/Preferences/ccache/ccache.conf' if MAC else '.config/ccache/ccache.conf')
    if not os.path.isdir(d): return ''
    return 'export CCACHE_DIR=%s' % shlex.quote(d) + (' CCACHE_CONFIGPATH=%s' % shlex.quote(c) if os.path.exists(c) else '')


def stat():
    print(root())
    for top, sub, names in os.walk(root()):
        if names: print('%8.1f MB %6d files  %s' % (sum(os.lstat(top + '/' + n).st_size for n in names) / 1e6, len(names), os.path.relpath(top, root())))


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['env']: print(env())
    elif a[:1] == ['stat']: stat()
    elif a[:1] == ['run'] and len(a) > 3:
        f = slot(a[1], int(a[2]))
        if f is not None: os.set_inheritable(f, True)           # (COMMAND has it: the place is free when it ends)
        os.environ['CG_SLOT'] = '1'
        os.execvp(a[3], a[3:])
    elif a[:1] in (['seed'], ['save']) and len(a) == 3:
        try: (seed if a[0] == 'seed' else save)(a[1], a[2])
        except (OSError, shutil.Error) as e: print('cgcache.py: %s: %s' % (a[0], e), file=sys.stderr)       # (only slower)
    else: sys.exit(__doc__)
