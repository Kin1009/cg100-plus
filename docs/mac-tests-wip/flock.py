"""flock.py [-n] FD | [-n] FILE COMMAND...: the two uses that run.sh makes of Linux's flock, for a Mac, which has no such program. The lock is
the kernel's own (flock(2)) and stays with the open file, so a lock on the shell's FD outlives this program and ends with the shell."""
import fcntl, subprocess, sys
a = sys.argv[1:]
how = fcntl.LOCK_EX
if a and a[0] == '-n': how |= fcntl.LOCK_NB; a = a[1:]
f = int(a[0]) if len(a) == 1 else open(a[0], 'a')
try: fcntl.flock(f, how)
except BlockingIOError: sys.exit(1)
sys.exit(subprocess.run(a[1:]).returncode if len(a) > 1 else 0)
