import sys
def ed(src, dst, subs):
    t = open(src, encoding='utf-8').read()
    for a, b in subs:
        assert t.count(a) == 1, (t.count(a), a[:80]); t = t.replace(a, b)
    open(dst, 'w', encoding='utf-8').write(t)
ed('/Volumes/Code/cg100-plus/cgos/sim/crashcov.c', sys.argv[1], [
('''#include <malloc.h>
extern char __executable_start, etext;
''', '''#ifdef __APPLE__                    /* the same on a Mac: its linker has no --wrap, crashhunt.py names these functions malloc and so on */
#include <mach-o/ldsyms.h>
#include <malloc/malloc.h>
#define __executable_start _mh_execute_header
#define malloc_usable_size malloc_size
#else
#include <malloc.h>
extern char __executable_start, etext;
#endif
'''),
('''void *__real_malloc(size_t n);
void *__real_calloc(size_t n, size_t m);
void *__real_realloc(void *p, size_t n);
void __real_free(void *p);
''', '''#ifdef __APPLE__                    /* (the default zone is AddressSanitizer's own, with its checks) */
static void *__real_malloc(size_t n) { return malloc_zone_malloc(malloc_default_zone(), n); }
static void *__real_calloc(size_t n, size_t m) { return malloc_zone_calloc(malloc_default_zone(), n, m); }
static void *__real_realloc(void *p, size_t n) { return malloc_zone_realloc(malloc_default_zone(), p, n); }
static void __real_free(void *p) { if(p) malloc_zone_free(malloc_default_zone(), p); }
#else
void *__real_malloc(size_t n);
void *__real_calloc(size_t n, size_t m);
void *__real_realloc(void *p, size_t n);
void __real_free(void *p);
#endif
''')])
ed('/Volumes/Code/cg100-plus/cgos/tests/crashhunt.py', sys.argv[2], [
("""' '.join('-Wl,--wrap=' + f for f in ('malloc', 'calloc', 'realloc', 'free'))""", """' '.join(WRAP % ((f,) * WRAP.count('%s')) for f in ('malloc', 'calloc', 'realloc', 'free'))"""),
("STORES = scratch.memory()\n", "STORES = scratch.memory()\nWRAP = '-Wl,-alias,___wrap_%s,_%s' if sys.platform == 'darwin' else '-Wl,--wrap=%s'\n")])
