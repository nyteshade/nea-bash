/* amiga_compat.c -- POSIX compatibility shim implementation for AmigaOS 3.2.3 */
/* Provides stub and real implementations of POSIX functions that bash expects */

#ifdef __SASC
static const char amiga_ver[] = "$VER: amiga_compat 0.1 (29.3.2026)";
#endif

#include "config.h"

/* Prevent devices/timer.h from defining its own struct timeval
   (which uses tv_secs/tv_micro instead of POSIX tv_sec/tv_usec).
   Must be set BEFORE any AmigaOS headers that might pull it in. */
#define DEVICES_TIMER_H 1

#include <exec/types.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <dos/datetime.h>
#include <dos/var.h>

#include <proto/exec.h>
#include <proto/dos.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

/* We include the shim struct definitions directly rather than through
   amiga_compat.h, because that header #defines function names to
   amiga_* prefixes which would conflict with our definitions here. */

/* Types from config.h: pid_t, uid_t, gid_t, mode_t, ssize_t, sigset_t */

struct sigaction {
    void (*sa_handler)(int);
    sigset_t sa_mask;
    int sa_flags;
};

/* From pwd.h shim */
struct passwd {
    char *pw_name;
    char *pw_passwd;
    int  pw_uid;
    int  pw_gid;
    char *pw_gecos;
    char *pw_dir;
    char *pw_shell;
};

/* From grp.h shim */
struct group {
    char  *gr_name;
    char  *gr_passwd;
    int   gr_gid;
    char  **gr_mem;
};

/* Prevent devices/timer.h from being included — it defines a conflicting
   struct timeval with tv_secs/tv_micro instead of POSIX tv_sec/tv_usec */
#define DEVICES_TIMER_H 1

/* POSIX-style timeval */
struct timeval {
    long tv_sec;
    long tv_usec;
};

struct timezone {
    int tz_minuteswest;
    int tz_dsttime;
};

/* Missing errno values */
#ifndef ENOSYS
#define ENOSYS 38
#endif
#ifndef ELOOP
#define ELOOP 40
#endif
#ifndef ENAMETOOLONG
#define ENAMETOOLONG 36
#endif
#ifndef ENOTEMPTY
#define ENOTEMPTY 39
#endif

/* From sys/times.h shim */
struct tms {
    clock_t tms_utime;
    clock_t tms_stime;
    clock_t tms_cutime;
    clock_t tms_cstime;
};

/* From termios.h shim */
typedef unsigned int tcflag_t;
typedef unsigned char cc_t;

#define NCCS 32

struct termios {
    tcflag_t c_iflag;
    tcflag_t c_oflag;
    tcflag_t c_cflag;
    tcflag_t c_lflag;
    cc_t     c_cc[NCCS];
};

/* ================================================================== */
/* String functions                                                    */
/* ================================================================== */

size_t amiga_strnlen(const char *s, size_t maxlen)
{
    size_t len;

    for (len = 0; len < maxlen && s[len] != '\0'; len++)
        ;
    return len;
}

int amiga_vsnprintf(char *buf, size_t size, const char *fmt, va_list ap)
{
    int result;

    if (size == 0)
        return 0;

    /* SAS/C vsprintf has no size limit — we rely on buffer being big enough.
       This is a known limitation. For safety, we write to the buffer directly
       and hope callers provide adequate space. A proper implementation would
       use a temporary large buffer. */
    result = vsprintf(buf, fmt, ap);

    /* Ensure null termination within bounds */
    if (result >= (int)size) {
        buf[size - 1] = '\0';
    }

    return result;
}

int amiga_snprintf(char *buf, size_t size, const char *fmt, ...)
{
    va_list ap;
    int result;

    va_start(ap, fmt);
    result = amiga_vsnprintf(buf, size, fmt, ap);
    va_end(ap);
    return result;
}

/* ================================================================== */
/* Process management                                                  */
/* ================================================================== */

pid_t amiga_getpid(void)
{
    struct Process *pr;

    pr = (struct Process *)FindTask(NULL);
    return (pid_t)pr;
}

pid_t amiga_getppid(void)
{
    /* AmigaOS has no parent process concept in the Unix sense.
       Return our own PID as a safe stub. */
    return amiga_getpid();
}

pid_t amiga_waitpid(pid_t pid, int *status, int options)
{
    /* Stub — real implementation will track child processes spawned
       via CreateNewProc/SystemTags */
    if (status)
        *status = 0;
    errno = ECHILD;
    return (pid_t)-1;
}

int amiga_execve(const char *path, char *const argv[], char *const envp[])
{
    /* Stub — will use SystemTags() in the real implementation */
    errno = ENOSYS;
    return -1;
}

int amiga_pipe(int fd[2])
{
    /* Stub — real implementation will use PIPE: device */
    errno = ENOSYS;
    return -1;
}

/* ================================================================== */
/* File descriptor operations                                          */
/* ================================================================== */

int amiga_dup(int oldfd)
{
    /* Stub — SAS/C file descriptors need custom handling */
    errno = ENOSYS;
    return -1;
}

int amiga_dup2(int oldfd, int newfd)
{
    /* Stub — will implement with SAS/C's file descriptor table */
    errno = ENOSYS;
    return -1;
}

int amiga_fcntl(int fd, int cmd, ...)
{
    /* Minimal implementation — handle the common cases */
    switch (cmd) {
    case 1: /* F_GETFD */
        return 0;
    case 2: /* F_SETFD */
        return 0;
    case 3: /* F_GETFL */
        return 0;
    case 4: /* F_SETFL */
        return 0;
    default:
        errno = EINVAL;
        return -1;
    }
}

int amiga_ioctl(int fd, unsigned long request, ...)
{
    /* Stub — TIOCGWINSZ will be implemented via console.device */
    errno = ENOSYS;
    return -1;
}

/* ================================================================== */
/* Signal handling                                                     */
/* ================================================================== */

/* Internal signal handler table */
static struct sigaction sig_handlers[20]; /* _NSIG */
static unsigned long sig_blocked = 0;

int amiga_sigaction(int sig, const struct sigaction *act,
                    struct sigaction *oact)
{
    if (sig < 0 || sig >= 20) {
        errno = EINVAL;
        return -1;
    }

    if (oact)
        *oact = sig_handlers[sig];
    if (act)
        sig_handlers[sig] = *act;

    /* Map SIGINT to AmigaOS Ctrl-C signal bit */
    if (act && sig == SIGINT) {
        if (act->sa_handler == SIG_IGN) {
            /* Disable Ctrl-C checking */
            struct Process *pr;
            pr = (struct Process *)FindTask(NULL);
            /* Clear the signal */
            SetSignal(0L, SIGBREAKF_CTRL_C);
        }
    }

    return 0;
}

int amiga_sigemptyset(sigset_t *set)
{
    *set = 0;
    return 0;
}

int amiga_sigfillset(sigset_t *set)
{
    *set = ~0UL;
    return 0;
}

int amiga_sigaddset(sigset_t *set, int sig)
{
    if (sig < 0 || sig >= 20) {
        errno = EINVAL;
        return -1;
    }
    *set |= (1UL << sig);
    return 0;
}

int amiga_sigdelset(sigset_t *set, int sig)
{
    if (sig < 0 || sig >= 20) {
        errno = EINVAL;
        return -1;
    }
    *set &= ~(1UL << sig);
    return 0;
}

int amiga_sigismember(const sigset_t *set, int sig)
{
    if (sig < 0 || sig >= 20) {
        errno = EINVAL;
        return -1;
    }
    return (*set & (1UL << sig)) ? 1 : 0;
}

int amiga_sigprocmask(int how, const sigset_t *set,
                      sigset_t *oset)
{
    if (oset)
        *oset = sig_blocked;

    if (set) {
        switch (how) {
        case 0: /* SIG_BLOCK */
            sig_blocked |= *set;
            break;
        case 1: /* SIG_UNBLOCK */
            sig_blocked &= ~(*set);
            break;
        case 2: /* SIG_SETMASK */
            sig_blocked = *set;
            break;
        default:
            errno = EINVAL;
            return -1;
        }
    }

    return 0;
}

int amiga_kill(pid_t pid, int sig)
{
    struct Task *task;

    if (sig == 0) {
        /* Signal 0 just checks if process exists */
        task = (struct Task *)pid;
        /* Can't easily verify task pointer validity on AmigaOS */
        return 0;
    }

    if (pid == amiga_getpid()) {
        /* Sending signal to ourselves */
        if (sig == SIGINT) {
            Signal(FindTask(NULL), SIGBREAKF_CTRL_C);
        }
        return 0;
    }

    /* Sending to another process — use Signal() with CTRL_C for SIGINT */
    task = (struct Task *)pid;
    if (sig == SIGINT || sig == SIGTERM) {
        Signal(task, SIGBREAKF_CTRL_C);
    }

    return 0;
}

/* ================================================================== */
/* User/group stubs — AmigaOS is single-user                          */
/* ================================================================== */

uid_t amiga_getuid(void)  { return 0; }
uid_t amiga_geteuid(void) { return 0; }
gid_t amiga_getgid(void)  { return 0; }
gid_t amiga_getegid(void) { return 0; }

int amiga_setuid(uid_t uid)
{
    if (uid != 0) {
        errno = EPERM;
        return -1;
    }
    return 0;
}

int amiga_setgid(gid_t gid)
{
    if (gid != 0) {
        errno = EPERM;
        return -1;
    }
    return 0;
}

/* ================================================================== */
/* Password database stubs                                             */
/* ================================================================== */

static struct passwd amiga_pw = {
    "amiga",        /* pw_name */
    "",             /* pw_passwd */
    0,              /* pw_uid */
    0,              /* pw_gid */
    "Amiga User",   /* pw_gecos */
    "SYS:",         /* pw_dir */
    "C:bash"        /* pw_shell */
};

struct passwd *amiga_getpwuid(int uid)
{
    return &amiga_pw;
}

struct passwd *amiga_getpwnam(const char *name)
{
    return &amiga_pw;
}

struct passwd *amiga_getpwent(void)
{
    static int called = 0;

    if (!called) {
        called = 1;
        return &amiga_pw;
    }
    called = 0;
    return NULL;
}

void amiga_setpwent(void) { }
void amiga_endpwent(void) { }

/* ================================================================== */
/* Group database stubs                                                */
/* ================================================================== */

static char *grp_members[] = { "amiga", NULL };

static struct group amiga_grp = {
    "amiga",        /* gr_name */
    "",             /* gr_passwd */
    0,              /* gr_gid */
    grp_members     /* gr_mem */
};

struct group *amiga_getgrgid(int gid)
{
    return &amiga_grp;
}

struct group *amiga_getgrnam(const char *name)
{
    return &amiga_grp;
}

/* ================================================================== */
/* Environment variable handling                                       */
/* ================================================================== */

int amiga_setenv(const char *name, const char *value, int overwrite)
{
    char *buf;
    int len;

    if (!name || name[0] == '\0' || strchr(name, '=') != NULL) {
        errno = EINVAL;
        return -1;
    }

    if (!overwrite && getenv(name) != NULL)
        return 0;

    /* Build "NAME=VALUE" string for putenv */
    len = strlen(name) + strlen(value) + 2;
    buf = (char *)malloc(len);
    if (!buf) {
        errno = ENOMEM;
        return -1;
    }
    sprintf(buf, "%s=%s", name, value);

    /* Also set in AmigaOS ENV: for child processes */
    SetVar((STRPTR)name, (STRPTR)value, -1, GVF_GLOBAL_ONLY);

    return putenv(buf);
    /* Note: putenv takes ownership of the string in some implementations.
       SAS/C's putenv copies, so we should free — but leaking is safer
       than double-free. TODO: verify SAS/C putenv behavior. */
}

int amiga_unsetenv(const char *name)
{
    /* Remove from AmigaOS ENV: */
    DeleteVar((STRPTR)name, GVF_GLOBAL_ONLY);

    /* Remove from C environment — putenv with no '=' removes on some
       systems. SAS/C may not support this. As a fallback, set to empty. */
    {
        char *buf;
        int len;

        len = strlen(name) + 2;
        buf = (char *)malloc(len);
        if (buf) {
            sprintf(buf, "%s=", name);
            putenv(buf);
        }
    }

    return 0;
}

/* ================================================================== */
/* Time functions                                                      */
/* ================================================================== */

unsigned int amiga_sleep(unsigned int seconds)
{
    Delay(seconds * 50);   /* Delay() takes ticks, 50 ticks = 1 second */
    return 0;
}

int amiga_usleep(unsigned long usec)
{
    unsigned long ticks;

    ticks = usec / 20000;  /* 1 tick = 20ms = 20000us */
    if (ticks < 1)
        ticks = 1;
    Delay(ticks);
    return 0;
}

int amiga_gettimeofday(struct timeval *tv, struct timezone *tz)
{
    time_t now;

    if (tv) {
        now = time(NULL);
        tv->tv_sec = now;
        tv->tv_usec = 0;
    }
    if (tz) {
        tz->tz_minuteswest = 0;
        tz->tz_dsttime = 0;
    }
    return 0;
}

clock_t amiga_times(struct tms *buf)
{
    if (buf) {
        buf->tms_utime = clock();
        buf->tms_stime = 0;
        buf->tms_cutime = 0;
        buf->tms_cstime = 0;
    }
    return clock();
}

/* ================================================================== */
/* File system stubs                                                   */
/* ================================================================== */

mode_t amiga_umask(mode_t mask)
{
    static mode_t current_mask = 022;
    mode_t old;

    old = current_mask;
    current_mask = mask & 0777;
    return old;
}

/* ================================================================== */
/* Terminal stubs — Phase 5 will implement via console.device          */
/* ================================================================== */

int amiga_tcgetattr(int fd, struct termios *t)
{
    if (t) {
        memset(t, 0, sizeof(struct termios));
        t->c_lflag = 0x0010 | 0x0001; /* ICANON | ECHO */
    }
    return 0;
}

int amiga_tcsetattr(int fd, int action, const struct termios *t)
{
    return 0;
}

unsigned int amiga_cfgetospeed(const struct termios *t)
{
    return 9600;
}

/* ================================================================== */
/* System info stubs                                                   */
/* ================================================================== */

char *amiga_ttyname(int fd)
{
    static char tty_name[] = "CON:";
    if (isatty(fd))
        return tty_name;
    return NULL;
}

int amiga_uname(struct utsname *buf)
{
    if (!buf) {
        errno = EFAULT;
        return -1;
    }
    strcpy(buf->sysname, "AmigaOS");
    strcpy(buf->nodename, "amiga");
    strcpy(buf->release, "3.2.3");
    strcpy(buf->version, "3.2.3");
    strcpy(buf->machine, "m68k");
    return 0;
}

int amiga_gethostname(char *name, int len)
{
    if (!name || len == 0) {
        errno = EINVAL;
        return -1;
    }
    strncpy(name, "amiga", len);
    name[len - 1] = '\0';
    return 0;
}
