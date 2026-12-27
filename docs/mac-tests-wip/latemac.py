"""What latetest.py's parts 2 and 3 do with objcopy, GNU ld and /proc on Linux, for an Intel Mac: each pack is a segment of its own in
the program (Linux: a section between two pages of padding), which mprotect hides and shows in the same way.
A segment starts and ends on a page, so there is no padding. The checks are latetest.py's own, the same ones."""
import bisect, os, re, struct, subprocess

CC = 'gcc -w -O1 -fno-pie -DM2_HOST -DCG_LATE_TEST -include ../sim/simhost.h -D_XOPEN_SOURCE=700 -D_DARWIN_C_SOURCE'.split()       # (sim/build.sh's HOST)
# os.h's os_list_end is in every file, one for all of them: this linker can't join those of a renamed file, which gets it by address
SHARED = ['-Dos_list_end=(*os_list_end_())']
SCRIBBLE = {'MallocScribble': '1'}      # (what is freed is overwritten: only what is in use is looked at; it says so on stderr)


def rename(path, name, code):
    """what objcopy --rename-section does: an object file's constants, and its code when asked, into the segment `name`.
    A constant that holds pointers is in __DATA,__const; without -fPIE Linux's compiler has it in .rodata with the others.
    The kinds of section that the linker joins with other files' equal ones (texts, numbers) become plain ones."""
    b = bytearray(open(path, 'rb').read())
    assert struct.unpack_from('<I', b)[0] == 0xfeedfacf, path
    p = 32
    for _ in range(struct.unpack_from('<I', b, 16)[0]):
        cmd, size = struct.unpack_from('<II', b, p)
        if cmd == 0x19:             # LC_SEGMENT_64: its sections
            for i in range(struct.unpack_from('<I', b, p + 64)[0]):
                q = p + 72 + 80 * i
                sect, seg = (bytes(b[q + k:q + k + 16]).split(b'\0')[0].decode() for k in (0, 16))
                flags, = struct.unpack_from('<I', b, q + 64)
                if (seg, sect) == ('__TEXT', '__text') and not code: continue
                if (seg, sect) != ('__DATA', '__const') and (seg != '__TEXT' or sect == '__eh_frame'): continue
                b[q + 16:q + 32] = name.encode().ljust(16, b'\0')
                if flags & 255 in (2, 3, 4, 14): struct.pack_into('<I', b, q + 64, flags & ~255)
        p += size
    struct.pack_into('<I', b, 24, struct.unpack_from('<I', b, 24)[0] & ~0x2000)       # (each section whole: a plain one may start with a number without a name)
    open(path, 'wb').write(b)


def ends(names):
    """where each pack begins and ends, under the names of Linux's two pages of padding"""
    one = 'extern _Bool os_list_end; _Bool *os_list_end_(void) { return &os_list_end; }\n'
    return one + ''.join('extern char const late_%s_%s[] __asm("segment$%s$late_%s");\n' % (n, w, e, n) for n in names for w, e in (('head', 'start'), ('tail', 'end')))


def link(tmp, share, objects):
    """the shared packs far from everything else, as on Linux (above 4 GB: below it a Mac's program has nothing)"""
    at = [a for i, n in enumerate(share) for a in ('-Wl,-segaddr,late_%s,%#x' % (n, 0x15b6d1000 + 0x400000 * i),)]
    names = sorted({m.group(1) for m in re.finditer(r'segment\$start\$late_(\w+)', open(tmp + '/hook.c').read())})
    at += ['-Wl,-segprot,late_%s,rwx,rwx' % n for n in names]            # (the loader puts the C library's addresses in their tables)
    wrap = ['-Wl,-alias,___wrap_%s,_%s' % (f, f) for f in ('os_text', 'm2_draw', 'm2_draw_color')]
    open(tmp + '/objects', 'w').write('\n'.join(os.path.abspath(o) for o in objects) + '\n')
    return subprocess.run(['gcc', '-w', '-Wl,-w', '-Wl,-no_pie', '-Wl,-no_compact_unwind', '-Wl,-map,' + tmp + '/map'] + wrap + at
                          + ['-o', tmp + '/sim', '-Wl,-filelist,' + tmp + '/objects', '-lm']).returncode


def places(path):
    """(address, length, object file) of everything in the program's own writable memory, from the linker's map"""
    text = open(path, errors='replace').read()
    files = {int(n): os.path.basename(f)[:-2] for n, f in re.findall(r'^\[ *(\d+)\] (\S+\.o)$', text, re.M)}
    data = [(int(a, 16), int(a, 16) + int(n, 16)) for a, n in re.findall(r'^0x(\w+)\s+0x(\w+)\s+__DATA\s', text, re.M)]
    lo, hi = min(a for a, _ in data), max(b for _, b in data)
    return sorted((int(a, 16), int(n, 16), files[int(f)]) for a, n, f in re.findall(r'^0x(\w+)\s+0x(\w+)\s+\[ *(\d+)\]', text, re.M)
                  if lo <= int(a, 16) < hi and int(n, 16) and int(f) in files)
