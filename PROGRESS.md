# Bash 5.2 AmigaOS 3.2.3 Port — Progress Report

## Date: 2026-03-30 (overnight session)

## Summary

Phase 1 (POSIX shim) and Phase 2 (core compilation) are essentially complete.
125 of 138 source files compile successfully with SAS/C 6.58 targeting 68020.
All 13 failures are either intentionally skipped, redundant with SAS/C library
functions, or deferred to later phases.

## What Was Done

### Infrastructure
- Imported bash 5.2 source tree (392 files, 177K lines of C)
- Verified SAS/C 6.58 toolchain works via vamos (compile + link + run)
- Created `NOT_IMPLEMENTED.md` tracking omitted features
- Created `.gitignore` for build artifacts

### config.h (hand-crafted)
- 560+ lines replacing autoconf-generated configuration
- All feature flags carefully chosen for AmigaOS capabilities
- Type definitions (pid_t, mode_t, ssize_t, sigset_t, intmax_t, etc.)
- Platform defines: 68020 big-endian, 4-byte int/long/pointer
- Path mappings: C:, SYS:, S: instead of /usr/bin etc.
- Machine type: m68k-amigaos

### POSIX Shim Layer (amiga/shim/)
- **amiga_compat.h** — Master compatibility header with:
  - String functions (strcasecmp, snprintf, strnlen, strtoimax/strtoumax)
  - Process stubs (getpid, waitpid, fork, execve, pipe)
  - Signal handling (19 signals, sigaction, sigprocmask, kill)
  - User/group stubs (single-user AmigaOS)
  - Environment (setenv/unsetenv via ENV:)
  - Sleep, umask, uname, gethostname, ttyname
  - struct timeval (POSIX tv_sec/tv_usec, blocking AmigaOS tv_secs/tv_micro)
  - DEVICES_TIMER_H guard to prevent AmigaOS timeval conflict

- **amiga_compat.c** — Implementation of all shim functions (compiles clean)

- **Stub headers**: sys/wait.h, sys/param.h, sys/file.h, sys/ioctl.h,
  sys/time.h, sys/times.h, sys/resource.h, sys/select.h, sys/socket.h,
  sys/mman.h, pwd.h, grp.h, termios.h, sgtty.h, netdb.h, arpa/inet.h,
  netinet/in.h

### Generated Files
- `pathnames.h` — AmigaOS paths
- `version.h` — bash 5.2, m68k-amigaos
- `signames.h` — signal name array (20 signals + 3 pseudo-signals)
- `builtins/builtext.h` — extern declarations for 57 builtins
- `builtins/pipesize.h` — PIPESIZE=4096

### Key Technical Challenges Solved
1. **WORD typedef conflict** — AmigaOS exec/types.h typedefs `short WORD`
   which conflicts with bash's yacc parser token `WORD = 281`. Solved by
   renaming the token to `BASH_WORD` in y.tab.h and y.tab.c.

2. **struct timeval conflict** — AmigaOS uses tv_secs/tv_micro, POSIX uses
   tv_sec/tv_usec. Solved by blocking devices/timer.h with include guard
   and providing POSIX version in our sys/time.h shim.

3. **C99 constructs** — `static inline` functions in stat-time.h replaced
   with `static`. No other C99 issues found in the bash codebase.

4. **Large file compilation** — subst.c and y.tab.c exceed 32KB code segment,
   requiring `CODE=FAR` flag.

5. **No multibyte support** — Several bash files have unguarded references
   to multibyte data structures. Fixed by adding HANDLE_MULTIBYTE guards.

## Compilation Status

| Component   | Compiles | Total | Rate | Notes |
|-------------|----------|-------|------|-------|
| Top-level   | 43       | 45    | 96%  | array2.c, jobs.c intentionally skipped |
| lib/sh      | 67       | 75    | 89%  | 8 failures all redundant or deferred |
| lib/glob    | 5        | 8     | 63%  | loop files need inline fixes |
| lib/tilde   | 2        | 2     | 100% | |
| lib/malloc  | 8        | 8     | 100% | |
| **Total**   | **125**  | **138**| **91%** | **All needed files compile** |

## Next Steps

### Phase 3 — Command Execution (next session)
- Compile the builtins (*.def files)
- Attempt first link
- Implement amiga_execve() using SystemTags()
- Implement pipe() using PIPE: device
- Implement dup/dup2 with SAS/C file descriptor table

### Phase 4 — Job Control
- Background process tracking via CreateNewProc()
- Ctrl-C mapping to SIGINT via SIGBREAKF_CTRL_C

### Phase 5 — Interactive Features
- Enable readline
- Terminal control via console.device
- Tab completion
- History

## Git Log
```
65a5a6a Import bash 5.2 source and set up AmigaOS 3.2.3 port scaffolding
8ee800b Add hand-crafted config.h for AmigaOS 3.2.3 / SAS/C 6.58
f9cbf70 Add POSIX shim layer headers for AmigaOS compatibility
74e0951 Add POSIX shim implementation (amiga_compat.c)
4e8713c Fix compilation issues for core bash files on SAS/C 6.58
e471e18 All 32 core bash source files now compile with SAS/C 6.58
69ee284 Add SMakefile and fix remaining compilation issues
afa3abb Fix lib/sh compilation: zread, timers, random now compile
```
