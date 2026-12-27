import sys
src, dst = sys.argv[1:3]
t = open(src, encoding='utf-8').read()
def sub(a, b, n=1):
    global t
    assert t.count(a) == n, (t.count(a), a[:80])
    t = t.replace(a, b)
sub("MAC = sys.platform == 'darwin'          # (1. can be checked there; 2. and 3. need Linux: objcopy, /proc)",
    "MAC = sys.platform == 'darwin'          # (its linker, object files and memory map are not Linux's: latemac.py)")
sub("import bisect, functools, glob, os, re,", "import bisect, functools, glob, os, platform, re,")
sub("if MAC: print('latetest: passed %d of %d (1. only: 2. and 3. need Linux)' % (passed, total)); sys.exit()",
    "if MAC and platform.machine() != 'x86_64': print('latetest: passed %d of %d (1. only: 2. and 3. need an Intel Mac or Linux)' % (passed, total)); sys.exit()     # (Apple's chips refuse memory that is written and run)\nif MAC: import latemac")
sub('''#define _GNU_SOURCE
#include <malloc.h>
#include <signal.h>''', '''#define _GNU_SOURCE
#ifdef __APPLE__
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <mach-o/getsect.h>
#include <mach-o/ldsyms.h>
#include <pthread.h>
#define PC(c) ((c)->uc_mcontext->__ss.__rip)
#else
#include <malloc.h>
#define PC(c) ((c)->uc_mcontext.gregs[REG_RIP])
#endif
#include <signal.h>''')
sub('#include <ucontext.h>\n#include <unistd.h>', '#include <sys/ucontext.h>\n#include <unistd.h>')
sub("if(((ucontext_t *)c)->uc_mcontext.gregs[REG_RIP] == (long)at)", "if(PC((ucontext_t *)c) == (long)at)")
sub("(void *)((ucontext_t *)c)->uc_mcontext.gregs[REG_RIP]);", "(void *)PC((ucontext_t *)c));")
sub('''    sigaction(SIGSEGV, &a, NULL);
    if(getenv("LATE_LOOK")) mallopt(M_PERTURB, 0xa5);       /* (what is freed is overwritten: only what is in use is looked at) */
''', '''    sigaction(SIGSEGV, &a, NULL);
#ifdef __APPLE__
    sigaction(SIGBUS, &a, NULL);            /* (what a protected page gives there) */
#else
    if(getenv("LATE_LOOK")) mallopt(M_PERTURB, 0xa5);       /* (what is freed is overwritten: only what is in use is looked at; a Mac: MallocScribble, below) */
#endif
''')
a = t.index('static void look(late_t const *p, int start)           /*'); b = t.index('%s\n/* the parts that something runs in')
t = t[:a] + '''static void look_in(late_t const *p, int start, unsigned long a, unsigned long b, char const *where)
{
    for(unsigned long *q = (unsigned long *)a; (unsigned long)q < b; q++)
        if(*q >= (unsigned long)p->ram && *q < (unsigned long)p->ram + p->len && q != (unsigned long *)&p->ram) {
            int i = 0;
            if(start) { if(nwas < 64) { was[nwas].q = q; was[nwas++].v = ~*q; } continue; }
            while(i < nwas && (was[i].q != q || was[i].v != ~*q)) i++;
            if(i == nwas) fprintf(stderr, "LATE pointer %%s %%lx %%s %%lx\\\\n", name(p), (unsigned long)q, where, *q);
        }
}
static void look(late_t const *p, int start)           /* pointers into it, in everything writable but the stack */
{
#ifdef __APPLE__
    unsigned long n;
    char *data = (char *)getsegmentdata(&_mh_execute_header, "__DATA", &n);
    if(!start && data) look_in(p, 0, (unsigned long)data, (unsigned long)data + n, "static");
    mach_vm_address_t a = 0;
    mach_vm_size_t len = 0;
    natural_t depth = 0;
    for(;; a += len) {                          /* (malloc's own regions have its tags) */
        vm_region_submap_info_data_64_t i;
        mach_msg_type_number_t c = VM_REGION_SUBMAP_INFO_COUNT_64;
        if(mach_vm_region_recurse(mach_task_self(), &a, &len, &depth, (vm_region_recurse_info_t)&i, &c)) break;
        if(i.is_submap) { depth++; len = 0; continue; }
        if(i.user_tag >= VM_MEMORY_MALLOC && i.user_tag <= VM_MEMORY_MALLOC_PROB_GUARD && i.user_tag != VM_MEMORY_SBRK && (i.protection & 3) == 3) look_in(p, start, a, a + len, "heap");
    }
#else
    FILE *f = fopen("/proc/self/maps", "r");
    char l[400], r[8], w[300];
    unsigned long a, b;
    while(fgets(l, sizeof l, f)) {
        w[0] = 0;
        if(sscanf(l, "%%lx-%%lx %%7s %%*s %%*s %%*s %%299s", &a, &b, r, w) < 3 || r[1] != 'w' || r[0] != 'r' || (w[0] == '[' && strcmp(w, "[heap]")) || strstr(w, ".so")) continue;
        if(start && a < 1UL << 32) continue;
        look_in(p, start, a, b, w[0] == '[' ? "heap" : "static");
    }
    fclose(f);
#endif
}
''' + t[b:]
sub('''    extern void *__libc_stack_end;
    unsigned long here = 0, *end = __libc_stack_end;
''', '''#ifdef __APPLE__
    unsigned long here = 0, *end = pthread_get_stackaddr_np(pthread_self());
#else
    extern void *__libc_stack_end;
    unsigned long here = 0, *end = __libc_stack_end;
#endif
''')
sub("    open(tmp + '/hook.c', 'w').write(HOOK", "    if MAC: decl = latemac.ends(SRC) + decl\n    open(tmp + '/hook.c', 'w').write(HOOK")
sub("    base = 'gcc -w -O1 -fno-pie -fno-merge-constants -DM2_HOST -DCG_LATE_TEST'.split()", "    base = 'gcc -w -O1 -fno-pie -fno-merge-constants -DM2_HOST -DCG_LATE_TEST'.split()\n    if MAC: base = latemac.CC")
sub("        rc = subprocess.run(base + fl + ['-c', f, '-o', o]).returncode", "        if n and MAC: fl += latemac.SHARED\n        rc = subprocess.run(base + fl + ['-c', f, '-o', o]).returncode")
sub("        if n: rc |= subprocess.run(['objcopy'", "        if n and MAC: rc or latemac.rename(o, 'late_' + n, n in SHARE)\n        elif n: rc |= subprocess.run(['objcopy'")
sub("    for f in ('head', 'hook', 'tail'):", "    for f in ('hook',) if MAC else ('head', 'hook', 'tail'):")
sub("    rc = subprocess.run(['gcc', '-w', '-no-pie', '-Wl,--wrap=os_text'", "    if MAC: rc = latemac.link(tmp, SHARE, pads + [o for _, o in made if o] + rest + ['../sim/build/assets.o'])\n    else: rc = subprocess.run(['gcc', '-w', '-no-pie', '-Wl,--wrap=os_text'")
sub("    where_ = sorted((int(a, 16)", "    where_ = latemac.places(tmp + '/map') if MAC else sorted((int(a, 16)")
sub("    slots = [int(a, 16) for a in re.findall(r'^\\s+0x(\\w+)\\s+cas_slot_name$', open(tmp + '/map').read(), re.M)]",
    "    slots = [int(a, 16) for a in re.findall(r'^\\s*0x(\\w+)\\s+(?:0x\\w+\\s+\\[ *\\d+\\] _)?cas_slot_name$', open(tmp + '/map', errors='replace').read(), re.M)]")
sub("if not l.startswith('LATE ')]", "if not l.startswith('LATE ') and not (MAC and re.match(r'\\S+\\(\\d+(?:,\\w+)?\\) malloc: ', l))]")
sub("shot(tmp + '/sim', j[0], LATE_LOOK='1', **more)", "shot(tmp + '/sim', j[0], LATE_LOOK='1', **(latemac.SCRIBBLE if MAC else {}), **more)")
open(dst, 'w', encoding='utf-8').write(t)
