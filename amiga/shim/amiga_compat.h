/* amiga_compat.h -- Master AmigaOS compatibility header for bash 5.2 */
/* This provides POSIX-ish functions and types missing from SAS/C 6.58 */

#ifndef _AMIGA_COMPAT_H_
#define _AMIGA_COMPAT_H_

#include <exec/types.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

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

/* sigset_t for our signal shim */
typedef unsigned long amiga_sigset_t;

/* sigaction structure */
struct sigaction {
    void (*sa_handler)(int);
    amiga_sigset_t sa_mask;
    int sa_flags;
};

#define SA_RESTART  0x01
#define SA_NOCLDSTOP 0x02

extern int amiga_sigaction(int sig, const struct sigaction *act,
                           struct sigaction *oact);
extern int amiga_sigemptyset(amiga_sigset_t *set);
extern int amiga_sigfillset(amiga_sigset_t *set);
extern int amiga_sigaddset(amiga_sigset_t *set, int sig);
extern int amiga_sigdelset(amiga_sigset_t *set, int sig);
extern int amiga_sigismember(const amiga_sigset_t *set, int sig);
extern int amiga_sigprocmask(int how, const amiga_sigset_t *set,
                             amiga_sigset_t *oset);
extern int amiga_kill(pid_t pid, int sig);

#define sigaction   amiga_sigaction
#define sigemptyset amiga_sigemptyset
#define sigfillset  amiga_sigfillset
#define sigaddset   amiga_sigaddset
#define sigdelset   amiga_sigdelset
#define sigismember amiga_sigismember
#define sigprocmask amiga_sigprocmask
#define kill        amiga_kill

#define SIG_BLOCK   0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2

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

#endif /* _AMIGA_COMPAT_H_ */
