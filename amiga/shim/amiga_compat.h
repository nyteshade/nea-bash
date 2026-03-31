/* amiga_compat.h -- Master AmigaOS compatibility header for bash 5.2 */
/* This provides POSIX-ish functions and types missing from SAS/C 6.58 */

#ifndef _AMIGA_COMPAT_H_
#define _AMIGA_COMPAT_H_

/* Block devices/timer.h FIRST — it defines struct timeval with
   tv_secs/tv_micro instead of POSIX tv_sec/tv_usec. Must be blocked
   before any AmigaOS header can pull it in transitively. */
#define DEVICES_TIMER_H 1

/* Include system headers. exec/types.h will be pulled in via
   unistd.h -> dos.h and defines WORD/BYTE/BOOL etc. as typedefs.
   The WORD typedef conflicts with bash's y.tab.h yacc token.
   Since typedefs can't be #undef'd, we handle this by patching
   y.tab.h and y.tab.c to rename the WORD token. See those files. */
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

/* Include our POSIX timeval definition — DEVICES_TIMER_H is blocked above,
   so AmigaOS's struct timeval (tv_secs/tv_micro) won't be available.
   We provide the POSIX version (tv_sec/tv_usec) via our sys/time.h shim. */
#include <sys/time.h>

/* ================================================================== */
/* Missing string functions                                            */
/* ================================================================== */

/* SAS/C has stricmp but bash expects strcasecmp */
#ifndef strcasecmp
#define strcasecmp stricmp
#endif
#ifndef strncasecmp
#define strncasecmp strnicmp
#endif

/* intmax_t == long on 68K, so strtoimax/strtoumax map to strtol/strtoul */
#define strtoimax(s,e,b) strtol(s,e,b)
#define strtoumax(s,e,b) strtoul(s,e,b)

/* Provide strnlen if not available */
extern size_t amiga_strnlen(const char *s, size_t maxlen);
#define strnlen amiga_strnlen

/* Provide snprintf/vsnprintf — SAS/C only has sprintf/vsprintf */
#include <stdarg.h>
extern int amiga_snprintf(char *buf, size_t size, const char *fmt, ...);
extern int amiga_vsnprintf(char *buf, size_t size, const char *fmt, va_list ap);
#define snprintf amiga_snprintf
#define vsnprintf amiga_vsnprintf

/* ================================================================== */
/* Process management stubs                                            */
/* ================================================================== */

/* AmigaOS process IDs — we use the Task pointer cast to long */
/* pid_t is defined in config.h as long */

extern pid_t amiga_getpid(void);
extern pid_t amiga_getppid(void);

#define getpid  amiga_getpid
#define getppid amiga_getppid

/* fork() — always fails on AmigaOS. Callers must use amiga_spawn(). */
#define fork() ((pid_t)-1)

/* waitpid stub */
#define WNOHANG   1
#define WUNTRACED 2

extern pid_t amiga_waitpid(pid_t pid, int *status, int options);
#define waitpid amiga_waitpid

/* exec family — we provide execve which uses SystemTags */
extern int amiga_execve(const char *path, char *const argv[], char *const envp[]);
#define execve amiga_execve

/* pipe() stub — returns PIPE: handles */
extern int amiga_pipe(int fd[2]);
#define pipe amiga_pipe

/* dup/dup2 */
extern int amiga_dup(int oldfd);
extern int amiga_dup2(int oldfd, int newfd);
#define dup  amiga_dup
#define dup2 amiga_dup2

/* fcntl stub */
extern int amiga_fcntl(int fd, int cmd, ...);
#define fcntl amiga_fcntl

/* ================================================================== */
/* Signal handling                                                     */
/* ================================================================== */

/* Additional signal numbers beyond what SAS/C provides */
/* SAS/C defines SIGABRT=1, SIGFPE=2, SIGILL=3, SIGINT=4, SIGSEGV=5, SIGTERM=6 */
#ifndef SIGHUP
#define SIGHUP   7
#endif
#ifndef SIGQUIT
#define SIGQUIT  8
#endif
#ifndef SIGPIPE
#define SIGPIPE  9
#endif
#ifndef SIGALRM
#define SIGALRM  10
#endif
#ifndef SIGCHLD
#define SIGCHLD  11
#endif
#ifndef SIGCONT
#define SIGCONT  12
#endif
#ifndef SIGSTOP
#define SIGSTOP  13
#endif
#ifndef SIGTSTP
#define SIGTSTP  14
#endif
#ifndef SIGTTIN
#define SIGTTIN  15
#endif
#ifndef SIGTTOU
#define SIGTTOU  16
#endif
#ifndef SIGUSR1
#define SIGUSR1  17
#endif
#ifndef SIGUSR2
#define SIGUSR2  18
#endif
#ifndef SIGWINCH
#define SIGWINCH 19
#endif

/* Redefine NSIG to cover our extended signals */
#undef _NSIG
#define _NSIG 20
#undef NSIG
#define NSIG _NSIG

/* sigset_t is typedef'd in config.h as unsigned long.
   sigaction struct, sigemptyset, sigfillset, sigaddset, sigdelset,
   sigismember are handled by bash's own sig.h when HAVE_POSIX_SIGNALS
   is not defined. We only provide sigprocmask, sigaction, and kill. */

/* sigaction structure — needed for bash's trap handling */
#ifndef _AMIGA_SIGACTION_DEFINED
#define _AMIGA_SIGACTION_DEFINED
struct sigaction {
    void (*sa_handler)(int);
    sigset_t sa_mask;
    int sa_flags;
};
#endif

#ifndef SA_RESTART
#define SA_RESTART  0x01
#endif
#ifndef SA_NOCLDSTOP
#define SA_NOCLDSTOP 0x02
#endif

extern int amiga_sigaction(int sig, const struct sigaction *act,
                           struct sigaction *oact);
extern int amiga_sigprocmask(int how, const sigset_t *set,
                             sigset_t *oset);
extern int amiga_kill(pid_t pid, int sig);

#define sigaction   amiga_sigaction
#define sigprocmask amiga_sigprocmask
#define kill        amiga_kill

#ifndef SIG_BLOCK
#define SIG_BLOCK   0
#endif
#ifndef SIG_UNBLOCK
#define SIG_UNBLOCK 1
#endif
#ifndef SIG_SETMASK
#define SIG_SETMASK 2
#endif

/* ================================================================== */
/* User/group stubs (AmigaOS is single-user)                          */
/* ================================================================== */

extern uid_t amiga_getuid(void);
extern uid_t amiga_geteuid(void);
extern gid_t amiga_getgid(void);
extern gid_t amiga_getegid(void);
extern int amiga_setuid(uid_t uid);
extern int amiga_setgid(gid_t gid);

#define getuid  amiga_getuid
#define geteuid amiga_geteuid
#define getgid  amiga_getgid
#define getegid amiga_getegid
#define setuid  amiga_setuid
#define setgid  amiga_setgid

/* ================================================================== */
/* Environment variable handling                                       */
/* ================================================================== */

/* SAS/C has getenv/putenv. We need setenv/unsetenv. */
extern int amiga_setenv(const char *name, const char *value, int overwrite);
extern int amiga_unsetenv(const char *name);

#define setenv   amiga_setenv
#define unsetenv amiga_unsetenv

/* ================================================================== */
/* File system helpers                                                 */
/* ================================================================== */

/* sleep/usleep */
extern unsigned int amiga_sleep(unsigned int seconds);
extern int amiga_usleep(unsigned long usec);

#define sleep  amiga_sleep
#define usleep amiga_usleep

/* getcwd is provided by SAS/C but we may need to override */
/* For now, use SAS/C's version */

/* umask stub */
extern mode_t amiga_umask(mode_t mask);
#define umask amiga_umask

/* ================================================================== */
/* Missing errno values                                                */
/* ================================================================== */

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

/* ================================================================== */
/* Miscellaneous                                                       */
/* ================================================================== */

/* PATH_MAX — AmigaOS has 256 char path limit typically */
#ifndef PATH_MAX
#define PATH_MAX 256
#endif

#ifndef MAXPATHLEN
#define MAXPATHLEN PATH_MAX
#endif

/* NAME_MAX */
#ifndef NAME_MAX
#define NAME_MAX 255
#endif

/* NULL device */
#ifndef DEV_NULL
#define DEV_NULL "NIL:"
#endif

/* Line terminator */
#define NEWLINE '\n'

/* getpgrp / setpgid stubs — no process groups on AmigaOS */
#define getpgrp()       amiga_getpid()
#define setpgid(p,g)    (0)
#define getpgid(p)      amiga_getpid()
#define tcsetpgrp(f,p)  (0)
#define tcgetpgrp(f)    amiga_getpid()

/* setsid stub */
#define setsid()        amiga_getpid()

/* ttyname stub */
extern char *amiga_ttyname(int fd);
#define ttyname amiga_ttyname

/* uname stub */
struct utsname {
    char sysname[32];
    char nodename[32];
    char release[32];
    char version[32];
    char machine[32];
};
extern int amiga_uname(struct utsname *buf);
#define uname amiga_uname

/* gethostname stub */
extern int amiga_gethostname(char *name, int len);
#define gethostname amiga_gethostname

#endif /* _AMIGA_COMPAT_H_ */
