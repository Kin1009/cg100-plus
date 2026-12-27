import sys
src, dst = sys.argv[1:3]
t = open(src, encoding='utf-8').read()
def sub(a, b, n=1):
    global t
    assert t.count(a) == n, (t.count(a), a[:90]); t = t.replace(a, b)
a = t.index("#else\n/* macOS has no perf_event: the instruction counts"); b = t.index("#define syscall(...) (-1)\n#endif\n")
t = t[:a] + '''#elif defined(__APPLE__)
/* macOS has no perf_event; the kernel counts each program's instructions (proc_pid_rusage), its own work for the program among them:
   that for new pages of memory is taken off again.
   Up to four counters over that one, used like perf_event's: a number to read, set to 0, stop and start again */
#include <libproc.h>
#include <sys/mman.h>
#include <sys/resource.h>
struct perf_event_attr { uint32_t type, size, config, exclude_kernel, exclude_hv; };
#define PERF_TYPE_HARDWARE 0
#define PERF_COUNT_HW_INSTRUCTIONS 0
#define SYS_perf_event_open 0
enum { PERF_EVENT_IOC_RESET, PERF_EVENT_IOC_DISABLE, PERF_EVENT_IOC_ENABLE };
#define COUNTER_FD 10000            /* (no file has such a number here) */
static struct { long long from, held; bool off; } counter[4];
static int counters;
static long long own, page;          /* what asking takes, and what the kernel does when the program first touches a page of memory */
static long long counted(void)
{
    struct rusage_info_v4 r;
    struct rusage u;
    if(proc_pid_rusage(getpid(), RUSAGE_INFO_V4, (rusage_info_t *)&r) || getrusage(RUSAGE_SELF, &u)) return 0;
    return (long long)r.ri_instructions - page * u.ru_minflt;
}
static void counter_learn(void)
{
    enum { N = 64, PAGE = 4096 };
    counted();
    long long a = counted(), b = counted();
    own = b - a;
    char volatile *p = mmap(NULL, N * PAGE, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if(p == MAP_FAILED) return;
    a = counted();
    for(int i = 0; i < N; i++) p[i * PAGE] = 1;
    b = counted();
    munmap((void *)p, N * PAGE);
    page = (b - a - own) / N;
}
static int counter_open(void)
{
    if(!page) counter_learn();
    if(counters == 4 || !counted()) return -1;
    counter[counters].from = counted();
    return COUNTER_FD + counters++;
}
static ssize_t counter_read(int fd, void *to, size_t n)
{
    if(fd < COUNTER_FD) return read(fd, to, n);
    int i = fd - COUNTER_FD;
    long long v = counter[i].off ? counter[i].held : counted() - counter[i].from - own;
    memcpy(to, &v, sizeof v);
    return sizeof v;
}
static int counter_ctl(int fd, int what)
{
    int i = fd - COUNTER_FD;
    long long v;
    counter_read(fd, &v, sizeof v);
    if(what == PERF_EVENT_IOC_RESET) v = 0;
    counter[i].held = v;
    if(what != PERF_EVENT_IOC_RESET) counter[i].off = what == PERF_EVENT_IOC_DISABLE;
    counter[i].from = counted() - v;
    return 0;
}
#define syscall(...) counter_open()
#define read(fd, to, n) counter_read(fd, to, n)
#define ioctl(fd, what, x) (fd >= COUNTER_FD ? counter_ctl(fd, what) : ioctl(fd, what, x))
#else
struct perf_event_attr { uint32_t type, size, config, exclude_kernel, exclude_hv; };
#define PERF_TYPE_HARDWARE 0
#define PERF_COUNT_HW_INSTRUCTIONS 0
#define SYS_perf_event_open 0
#define PERF_EVENT_IOC_RESET 0
#define PERF_EVENT_IOC_DISABLE 0
#define PERF_EVENT_IOC_ENABLE 0
''' + t[b:]
sub('''#if defined(__linux__)
    struct perf_event_attr a;''', '''    struct perf_event_attr a;''')
sub('''    cost_fd = perf_open(&a);
#else
    /* No Linux perf_event on macOS: report 0 instructions, keep the other counters. */
    cost_fd = -1;
#endif
''', '''    cost_fd = perf_open(&a);
''')
sub('''#if defined(__linux__)
            struct perf_event_attr a;''', '''            struct perf_event_attr a;''')
sub('''            fd = perf_open(&a);
#endif
''', '''            fd = perf_open(&a);
''')
open(dst, 'w', encoding='utf-8').write(t)
