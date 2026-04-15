/* config.h -- Configuration for bash 5.2 on AmigaOS 3.2.3 / SAS/C 6.58 */

/* Hand-crafted for the Amiga port. This replaces autoconf-generated config.h.
   Target: 68020+, AmigaOS 3.2.3, SAS/C 6.58, cross-compiled via vamos. */

#ifndef _CONFIG_H_
#define _CONFIG_H_

/* Ensure HAVE_CONFIG_H is defined as 1 for #if tests */
#ifndef HAVE_CONFIG_H
#define HAVE_CONFIG_H 1
#endif

/* ================================================================== */
/* Feature settings                                                    */
/* ================================================================== */

/* No job control — AmigaOS has no POSIX process groups or signals */
/* #undef JOB_CONTROL */
#define JOB_CONTROL_MISSING 1

/* Shell features we DO want */
#define ALIAS 1
#define PUSHD_AND_POPD 1
#define BRACE_EXPANSION 1
#define BANG_HISTORY 1
#define HISTORY 1
#define HELP_BUILTIN 1
#define RESTRICTED_SHELL 1
#define PROMPT_STRING_DECODE 1
#define SELECT_COMMAND 1
#define COMMAND_TIMING 1
#define ARRAY_VARS 1
#define DPAREN_ARITHMETIC 1
#define EXTENDED_GLOB 1
#define EXTGLOB_DEFAULT 1
#define GLOBASCII_DEFAULT 0
#define COND_COMMAND 1
#define ARITH_FOR_COMMAND 1
#define PROGRAMMABLE_COMPLETION 1
#define CASEMOD_ATTRS 1
#define CASEMOD_EXPANSIONS 1
#define FUNCTION_IMPORT 1
#define TRANSLATABLE_STRINGS 1

/* Features we DISABLE for AmigaOS */
/* #undef READLINE */              /* Phase 5 — will enable later */
/* #undef PROCESS_SUBSTITUTION */  /* Requires fork + named pipes */
/* #undef COPROCESS_SUPPORT */     /* Requires fork */
/* #undef COND_REGEXP */           /* No regex library yet */
/* #undef NETWORK_REDIRECTIONS */  /* No /dev/tcp */
/* #undef DEBUGGER */
/* #undef STRICT_POSIX */
/* #undef AFS */
/* #undef ENABLE_NLS */

#define NO_MULTIBYTE_SUPPORT 1
#define NAMED_PIPES_MISSING 1

/* Brace completion needs both BRACE_EXPANSION and READLINE */
/* #undef BRACE_COMPLETION */

#include "config-top.h"

/* ================================================================== */
/* Override config-top.h paths for AmigaOS                             */
/* ================================================================== */

#undef DEFAULT_PATH_VALUE
#define DEFAULT_PATH_VALUE "C:,SYS:Utilities,S:"

#undef STANDARD_UTILS_PATH
#define STANDARD_UTILS_PATH "C:,SYS:Utilities"

#undef DEFAULT_LOADABLE_BUILTINS_PATH
#define DEFAULT_LOADABLE_BUILTINS_PATH "LIBS:bash"

#undef DEFAULT_MAIL_DIRECTORY
/* No mail on Amiga */

#undef SYS_BASHRC
#undef SYS_BASH_LOGOUT

#undef DEFAULT_BASHRC
#define DEFAULT_BASHRC "S:.bashrc"

#undef USE_MKTEMP
#undef USE_MKSTEMP
#undef USE_MKDTEMP

/* ================================================================== */
/* C compiler characteristics                                          */
/* ================================================================== */

/* SAS/C supports const, volatile, and __stdarg but not inline or restrict */
/* #undef const */
/* #undef volatile */
#define inline __inline
#define restrict

#define HAVE_STRINGIZE 1
#define HAVE_LONG_DOUBLE 1   /* SAS/C supports long double (same as double) */
#define PROTOTYPES 1
#define __PROTOTYPES 1

/* SAS/C chars are signed by default */
/* #undef __CHAR_UNSIGNED__ */

/* SAS/C long long is 32-bit — same as long. Do NOT define these. */
/* #undef HAVE_LONG_LONG_INT */
/* #undef HAVE_UNSIGNED_LONG_LONG_INT */

/* ================================================================== */
/* Type sizes — 68K / SAS/C 6.58                                      */
/* ================================================================== */

#define SIZEOF_INT 4
#define SIZEOF_LONG 4
#define SIZEOF_CHAR_P 4
#define SIZEOF_SIZE_T 4
#define SIZEOF_DOUBLE 8
#define SIZEOF_INTMAX_T 4    /* No 64-bit integers on 68K SAS/C */
/* #undef SIZEOF_LONG_LONG */  /* long long is 32-bit, same as long */
/* #undef SIZEOF_WCHAR_T */

/* ================================================================== */
/* System type definitions                                             */
/* ================================================================== */

/* Types provided by SAS/C headers */
/* off_t — defined in stat.h as long, but not always included.
   Ensure it's always available. */
#include <stat.h>

/* mode_t — NOT provided, define it */
typedef unsigned short mode_t;

/* sig_atomic_t — defined in signal.h as int */
/* pid_t — NOT provided */
typedef long pid_t;

/* bits types for bash internals */
typedef short bits16_t;
typedef unsigned short u_bits16_t;
typedef int bits32_t;
typedef unsigned int u_bits32_t;

/* 64-bit type — use double as a placeholder (no true 64-bit int) */
typedef double bits64_t;

/* u_int, u_long — defined in sys/types.h */
/* ptrdiff_t — defined in stddef.h */
/* size_t — defined in sys/commsize.h */

/* ssize_t — NOT provided */
typedef int ssize_t;

/* intmax_t / uintmax_t — no stdint.h, use long */
typedef long intmax_t;
typedef unsigned long uintmax_t;

/* Limits for intmax_t (same as long on 68K) */
#define INTMAX_MAX  2147483647L
#define INTMAX_MIN  (-2147483647L - 1L)
#define UINTMAX_MAX 4294967295UL

/* uintptr_t — pointer-width unsigned int */
typedef unsigned long uintptr_t;

/* uid_t, gid_t — AmigaOS is single-user but bash expects these */
typedef unsigned short uid_t;
typedef unsigned short gid_t;

/* clock_t — defined in time.h as unsigned long */
/* time_t — defined in sys/commtime.h */

/* socklen_t — no sockets, but define for compilation */
typedef unsigned int socklen_t;

/* sigset_t — our POSIX signal set type */
typedef unsigned long sigset_t;

/* GETGROUPS_T — no getgroups on AmigaOS, but code references the type */
#define GETGROUPS_T int

/* #undef HAVE_MBSTATE_T */
/* #undef HAVE_QUAD_T */
/* #undef HAVE_WCHAR_T */
/* #undef HAVE_WCTYPE_T */
/* #undef HAVE_WINT_T */

/* #undef RLIMTYPE */
/* #undef GETGROUPS_T */

/* ================================================================== */
/* Machine architecture                                                */
/* ================================================================== */

#define STACK_DIRECTION (-1)  /* 68K stack grows downward */
#define WORDS_BIGENDIAN 1     /* 68K is big-endian */

/* ================================================================== */
/* Signal list declarations                                            */
/* ================================================================== */

/* #undef HAVE_DECL_SYS_SIGLIST */
/* #undef SYS_SIGLIST_DECLARED */
/* #undef UNDER_SYS_SIGLIST_DECLARED */
/* #undef HAVE_SYS_SIGLIST */
/* #undef HAVE_UNDER_SYS_SIGLIST */

#define HAVE_SYS_ERRLIST 1

/* #undef HAVE_TZNAME */
/* #undef HAVE_DECL_TZNAME */

/* ================================================================== */
/* Structure characteristics                                           */
/* ================================================================== */

/* SAS/C dirent has d_ino (as d_ino), d_namlen, no d_fileno */
#define HAVE_STRUCT_DIRENT_D_INO 1
/* #undef HAVE_STRUCT_DIRENT_D_FILENO */
#define HAVE_STRUCT_DIRENT_D_NAMLEN 1

/* #undef TIOCSTAT_IN_SYS_IOCTL */
/* #undef FIONREAD_IN_SYS_IOCTL */
/* #undef GWINSZ_IN_SYS_IOCTL */
/* #undef STRUCT_WINSIZE_IN_SYS_IOCTL */
/* #undef TM_IN_SYS_TIME */
/* #undef STRUCT_WINSIZE_IN_TERMIOS */
/* #undef SPEED_T_IN_SYS_TYPES */
/* #undef TERMIOS_LDISC */
/* #undef TERMIO_LDISC */

/* #undef HAVE_STRUCT_STAT_ST_BLOCKS */
/* #undef HAVE_STRUCT_TM_TM_ZONE */
/* #undef HAVE_TM_ZONE */

#define HAVE_TIMEVAL 1  /* provided by amiga/shim/sys/time.h */
/* #undef HAVE_STRUCT_TIMEZONE */

#define WEXITSTATUS_OFFSET 0

/* #undef HAVE_STRUCT_TIMESPEC */
/* #undef TIME_H_DEFINES_STRUCT_TIMESPEC */
/* #undef SYS_TIME_H_DEFINES_STRUCT_TIMESPEC */
/* #undef PTHREAD_H_DEFINES_STRUCT_TIMESPEC */

/* #undef HAVE_STRUCT_STAT_ST_ATIM_TV_NSEC */
/* #undef TYPEOF_STRUCT_STAT_ST_ATIM_IS_STRUCT_TIMESPEC */

/* ================================================================== */
/* Declaration characteristics                                         */
/* ================================================================== */

/* #undef HAVE_GETPW_DECLS */
/* #undef HAVE_RESOURCE */
/* #undef HAVE_LIBC_FNM_EXTMATCH */
/* #undef HAVE_DECL_AUDIT_USER_TTY */
/* #undef HAVE_DECL_CONFSTR */

#define HAVE_DECL_PRINTF 1
#define HAVE_DECL_SBRK 1  /* sbrk declared in SAS/C stdlib.h */
#define HAVE_DECL_STRCPY 1
/* #undef HAVE_DECL_STRSIGNAL */
/* #undef HAVE_DECL_STRTOLD */
/* #undef PRI_MACROS_BROKEN */
/* #undef STRTOLD_BROKEN */

/* strtol/strtoul declared in stdlib.h */
#define HAVE_DECL_STRTOL 1
#define HAVE_DECL_STRTOUL 1
/* #undef HAVE_DECL_STRTOIMAX */
/* #undef HAVE_DECL_STRTOLL */
/* #undef HAVE_DECL_STRTOULL */
/* #undef HAVE_DECL_STRTOUMAX */

/* ================================================================== */
/* System call and C library characteristics                           */
/* ================================================================== */

#define GETPGRP_VOID 1
/* #undef PGRP_PIPE */
/* #undef STAT_MACROS_BROKEN */
/* #undef OPENDIR_NOT_ROBUST */
/* #undef ULIMIT_MAXFDS */

#define CAN_REDEFINE_GETENV 1
#define HAVE_STD_PUTENV 1
/* #undef HAVE_STD_UNSETENV */
/* #undef HAVE_PRINTF_A_FORMAT */
/* #undef HAVE_LANGINFO_CODESET */
/* #undef HAVE_HASH_BANG_EXEC */  /* AmigaOS uses script bit, not #! */
/* #undef HAVE_DEV_FD */
/* #undef DEV_FD_PREFIX */
/* #undef HAVE_DEV_STDIN */
/* #undef ICONV_CONST */

/* #undef MUST_REINSTALL_SIGHANDLERS */
/* #undef HAVE_BSD_SIGNALS */
/* #undef HAVE_POSIX_SIGNALS */  /* We'll provide our own signal shim */
/* #undef HAVE_USG_SIGHOLD */
/* #undef UNUSABLE_RT_SIGNALS */

/* ================================================================== */
/* Presence of C library functions                                     */
/* ================================================================== */

/* Functions SAS/C DOES provide */
#define HAVE_BCOPY 1       /* macro in string.h -> memmove */
#define HAVE_BZERO 1       /* macro in string.h -> memset */
#define HAVE_DUP2 1        /* we'll provide in shim */
#define HAVE_GETCWD 1      /* in stdio.h */
#define HAVE_ISASCII 1     /* in ctype.h */
#define HAVE_ISPRINT 1
#define HAVE_ISSPACE 1
#define HAVE_ISXDIGIT 1
#define HAVE_MEMMOVE 1
#define HAVE_MEMSET 1
#define HAVE_PUTENV 1      /* in stdlib.h */
#define HAVE_RAISE 1       /* in signal.h */
#define HAVE_RENAME 1      /* in stdio.h */
#define HAVE_STRCASECMP 1  /* stricmp -> we'll macro it */
#define HAVE_STRCHR 1
#define HAVE_STRCOLL 1
#define HAVE_STRERROR 1
#define HAVE_STRFTIME 1    /* in time.h */
#define HAVE_STRPBRK 1
#define HAVE_STRSTR 1
#define HAVE_STRTOD 1
#define HAVE_STRTOL 1
#define HAVE_STRTOUL 1
#define HAVE_SETVBUF 1
#define HAVE_VPRINTF 1
#define HAVE_LSTAT 1       /* in stat.h */
#define HAVE_STPCPY 1      /* in string.h (SAS extension) */

/* Functions we provide in our POSIX shim */
#define HAVE_SNPRINTF 1
#define HAVE_VSNPRINTF 1

/* Functions SAS/C does NOT provide and we must stub or provide */
/* #undef HAVE_ARC4RANDOM */
/* #undef HAVE_ASPRINTF */
/* #undef HAVE_CHOWN */
/* #undef HAVE_CONFSTR */
/* #undef HAVE_DLCLOSE */
/* #undef HAVE_DLOPEN */
/* #undef HAVE_DLSYM */
/* #undef HAVE_DPRINTF */
/* #undef HAVE_EACCESS */
/* #undef HAVE_FACCESSAT */
#define HAVE_FCNTL 1    /* we'll provide in shim */
/* #undef HAVE_FNMATCH */  /* we'll use bash's built-in */
/* #undef HAVE_FPURGE */
/* #undef HAVE___FPURGE */
/* #undef HAVE_DECL_FPURGE */
/* #undef HAVE_GETADDRINFO */
/* #undef HAVE_GETENTROPY */
/* #undef HAVE_GETDTABLESIZE */
/* #undef HAVE_GETGROUPS */
/* #undef HAVE_GETHOSTBYNAME */
#define HAVE_GETHOSTNAME 1  /* provided by amiga_compat shim */
/* #undef HAVE_GETPAGESIZE */
/* #undef HAVE_GETPEERNAME */
/* #undef HAVE_GETPWENT */
/* #undef HAVE_GETPWNAM */
/* #undef HAVE_GETPWUID */
/* #undef HAVE_GETRANDOM */
/* #undef HAVE_GETRLIMIT */
/* #undef HAVE_GETRUSAGE */
/* #undef HAVE_GETSERVBYNAME */
/* #undef HAVE_GETSERVENT */
#define HAVE_GETTIMEOFDAY 1  /* provided by amiga_compat shim */
/* #undef HAVE_GETWD */
/* #undef HAVE_ICONV */
/* #undef HAVE_IMAXDIV */
/* #undef HAVE_INET_ATON */
/* #undef HAVE_ISBLANK */  /* C99 */
/* #undef HAVE_ISGRAPH */
/* #undef HAVE_ISWCTYPE */
/* #undef HAVE_ISWLOWER */
/* #undef HAVE_ISWUPPER */
/* #undef HAVE_KILL */     /* we'll provide in shim */
/* #undef HAVE_KILLPG */
/* #undef HAVE_LOCALE_CHARSET */
/* #undef HAVE_MBRLEN */
/* #undef HAVE_MBRTOWC */
/* #undef HAVE_MBSCASECMP */
/* #undef HAVE_MBSCHR */
/* #undef HAVE_MBSCMP */
/* #undef HAVE_MBSNRTOWCS */
/* #undef HAVE_MBSRTOWCS */
/* #undef HAVE_MKDTEMP */
/* #undef HAVE_MKFIFO */
#define HAVE_MKSTEMP 1     /* in unistd.h */
/* #undef HAVE_PATHCONF */
/* #undef HAVE_PSELECT */
/* #undef HAVE_RANDOM */
/* #undef HAVE_READLINK */
/* #undef HAVE_REGCOMP */
/* #undef HAVE_REGEXEC */
#define HAVE_SBRK 1        /* in stdlib.h */
/* #undef HAVE_SELECT */
/* #undef HAVE_SETDTABLESIZE */
/* #undef HAVE_SETENV */
/* #undef HAVE_SETITIMER */
/* #undef HAVE_SETLINEBUF */
/* #undef HAVE_SETLOCALE */
/* #undef HAVE_SETOSTYPE */
/* #undef HAVE_SETREGID */
/* #undef HAVE_SETRESGID */
/* #undef HAVE_SETRESUID */
/* #undef HAVE_SIGINTERRUPT */
/* #undef HAVE_POSIX_SIGSETJMP */
/* #undef HAVE_STRCASESTR */
/* #undef HAVE_STRCHRNUL */
#define HAVE_STRNLEN 1     /* we'll provide in shim */
#define HAVE_STRTOIMAX 1  /* intmax_t == long, so strtoimax == strtol */
/* #undef HAVE_STRTOLL */
/* #undef HAVE_STRTOULL */
#define HAVE_STRTOUMAX 1  /* uintmax_t == unsigned long, so strtoumax == strtoul */
/* #undef HAVE_STRSIGNAL */
/* #undef HAVE_SYSCONF */
/* #undef HAVE_SYSLOG */
/* #undef HAVE_TCGETATTR */
/* #undef HAVE_TCGETPGRP */
#define HAVE_TIMES 1  /* provided by amiga/shim/sys/times.h */
/* #undef HAVE_TOWLOWER */
/* #undef HAVE_TOWUPPER */
/* #undef HAVE_TTYNAME */
/* #undef HAVE_TZSET */
/* #undef HAVE_ULIMIT */
/* #undef HAVE_UNAME */
/* #undef HAVE_UNSETENV */
/* #undef HAVE_VASPRINTF */
/* #undef HAVE_WAITPID */  /* we'll provide in shim */
/* #undef HAVE_WAIT3 */
/* #undef HAVE_WCRTOMB */
/* #undef HAVE_WCSCOLL */
/* #undef HAVE_WCSDUP */
/* #undef HAVE_WCTYPE */
/* #undef HAVE_WCSWIDTH */
/* #undef HAVE_WCWIDTH */
/* #undef WCWIDTH_BROKEN */

/* ================================================================== */
/* Presence of system header files                                     */
/* ================================================================== */

/* Headers SAS/C DOES provide */
#define HAVE_DIRENT_H 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_LIMITS_H 1
#define HAVE_LOCALE_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STDARG_H 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_MEMORY_H 1     /* string.h provides memcpy etc */
#define HAVE_STDDEF_H 1
#define HAVE_SYS_DIR_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1

/* Headers SAS/C does NOT provide */
/* #undef HAVE_ARPA_INET_H */
/* #undef HAVE_DLFCN_H */
/* #undef HAVE_GRP_H */
/* #undef HAVE_INTTYPES_H */
/* #undef HAVE_LANGINFO_H */
/* #undef HAVE_LIBAUDIT_H */
/* #undef HAVE_LIBINTL_H */
/* #undef HAVE_MBSTR_H */
/* #undef HAVE_NDIR_H */
/* #undef HAVE_NETDB_H */
/* #undef HAVE_NETINET_IN_H */
#define HAVE_PWD_H 1  /* provided by amiga/shim/pwd.h */
/* #undef HAVE_REGEX_H */
/* #undef HAVE_STDBOOL_H */
/* #undef HAVE_STDINT_H */
/* #undef HAVE_SYSLOG_H */
/* #undef HAVE_SYS_FILE_H */
/* #undef HAVE_SYS_IOCTL_H */
/* #undef HAVE_SYS_MMAN_H */
/* #undef HAVE_SYS_NDIR_H */
/* #undef HAVE_SYS_PARAM_H */
/* #undef HAVE_SYS_PTE_H */
/* #undef HAVE_SYS_PTEM_H */
/* #undef HAVE_SYS_RANDOM_H */
/* #undef HAVE_SYS_RESOURCE_H */
/* #undef HAVE_SYS_SELECT_H */
/* #undef HAVE_SYS_SOCKET_H */
/* #undef HAVE_SYS_STREAM_H */
#define HAVE_SYS_TIME_H 1  /* provided by amiga/shim/sys/time.h */
#define HAVE_SYS_TIMES_H 1  /* provided by amiga/shim/sys/times.h */
/* #undef HAVE_SYS_WAIT_H */
/* #undef HAVE_TERMCAP_H */
/* #undef HAVE_TERMIO_H */
/* #undef HAVE_TERMIOS_H */
/* #undef HAVE_ULIMIT_H */
/* #undef HAVE_VARARGS_H */
/* #undef HAVE_WCHAR_H */
/* #undef HAVE_WCTYPE_H */
/* #undef HAVE_MALLOC_H */
/* #undef HAVE_STDIO_EXT_H */
/* #undef HAVE_ARGZ_H */

/* ================================================================== */
/* System library presence                                             */
/* ================================================================== */

/* #undef HAVE_LIBDL */
/* #undef HAVE_LIBSUN */
/* #undef HAVE_LIBSOCKET */
/* #undef GLIBC21 */
/* #undef SVR5 */
/* #undef SVR4_2 */
/* #undef SVR4 */

/* ================================================================== */
/* Memory management                                                   */
/* ================================================================== */

/* Use bash's own malloc for better control */
/* #undef USING_BASH_MALLOC */
#define DISABLE_MALLOC_WRAPPERS 1

/* No alloca — use C implementation */
#define C_ALLOCA 1
/* #undef HAVE_ALLOCA */
/* #undef HAVE_ALLOCA_H */

/* ================================================================== */
/* Miscellaneous                                                       */
/* ================================================================== */

/* #undef DUP2_BROKEN */
/* #undef GETCWD_BROKEN */
/* #undef DEV_FD_STAT_BROKEN */
/* #undef STRCOLL_BROKEN */
/* #undef ALT_ARRAY_IMPLEMENTATION */

/* #undef HAVE_LOCALECONV */
/* #undef HAVE_DCGETTEXT */
/* #undef HAVE_MEMPCPY */
/* #undef HAVE_MMAP */
/* #undef HAVE_MREMAP */
/* #undef HAVE_MUNMAP */
/* #undef HAVE_NL_LANGINFO */
#define HAVE_STRCSPN 1
#define HAVE_STRDUP 1      /* in string.h (SAS extension) */
/* #undef HAVE___ARGZ_COUNT */
/* #undef HAVE___ARGZ_NEXT */
/* #undef HAVE___ARGZ_STRINGIFY */

/* ================================================================== */
/* AmigaOS-specific defines                                            */
/* ================================================================== */

#define AMIGA 1
#define __amigaos__ 1

/* Tell bash sources they're building the shell (not standalone test programs) */
#define SHELL 1

/* SAS/C doesn't pass a third argument (env) to main() */
#define NO_MAIN_ENV_ARG 1

/* Machine type strings (normally set by configure) */
#define CONF_HOSTTYPE "m68k"
#define CONF_OSTYPE "amigaos3"
#define CONF_MACHTYPE "m68k-amigaos"
#define CONF_VENDOR "commodore"

/* i18n stubs — no NLS on AmigaOS but code references these */
#ifndef LOCALEDIR
#define LOCALEDIR "LOCALE:"
#endif
#ifndef PACKAGE
#define PACKAGE "bash"
#endif

/* Missing stat mode bits */
#ifndef S_IEXEC
#define S_IEXEC  0100
#endif
#ifndef S_IREAD
#define S_IREAD  0400
#endif
#ifndef S_IWRITE
#define S_IWRITE 0200
#endif
#ifndef S_ISUID
#define S_ISUID  04000
#endif
#ifndef S_ISGID
#define S_ISGID  02000
#endif
#ifndef S_ISVTX
#define S_ISVTX  01000
#endif

/* Define _POSIX_VERSION so posixwait.h uses 'int' for WAIT type
   instead of 'union wait'. We provide our own W* macros below. */
#define _POSIX_VERSION 199009L

/* Tell bash we handle wait status differently */
/* On AmigaOS, SystemTags() returns the exit code directly */
#define WEXITSTATUS(s)  ((s) & 0xFF)
#define WTERMSIG(s)     (0)
#define WIFEXITED(s)    (1)
#define WIFSIGNALED(s)  (0)
#define WIFSTOPPED(s)   (0)
#define WCOREDUMP(s)    (0)

/* AmigaOS path separator */
#define AMIGA_PATH_SEP '/'
#define AMIGA_VOLUME_SEP ':'

/* Null device */
#define DEV_NULL "NIL:"

#include "config-bot.h"

/* Include AmigaOS compatibility shim — provides POSIX function mappings.
   This must come after config-bot.h so all feature macros are finalized. */
#ifdef AMIGA
#include "amiga_compat.h"
#endif

#endif /* _CONFIG_H_ */
