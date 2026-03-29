# Bash 5.2 AmigaOS 3.2.3 Port — Not Implemented / Known Limitations

This document tracks features of bash 5.2 that are not implemented, partially
implemented, or behave differently in the AmigaOS 3.2.3 port.

## Legend
- **OMITTED** — Will not be implemented (no OS support, not meaningful on Amiga)
- **STUB** — Function exists but returns an error / does nothing
- **PARTIAL** — Partially working with known limitations
- **PLANNED** — Not yet implemented but intended

---

## Process Model

| Feature | Status | Notes |
|---------|--------|-------|
| `fork()` | OMITTED | AmigaOS has no fork. Commands run via `SystemTags()` / `CreateNewProc()` |
| Background jobs (`&`) | PLANNED | Will use `CreateNewProc()` — no true job control initially |
| `exec` builtin | PARTIAL | Can replace current process for simple cases |
| Subshells `(...)` | PLANNED | Will spawn new process, not fork |
| Process substitution `<(...)` | OMITTED | Requires fork + named pipes |
| Coprocesses (`coproc`) | OMITTED | Requires fork |

## Signals

| Feature | Status | Notes |
|---------|--------|-------|
| `trap` builtin | PARTIAL | Maps to Exec signal bits where possible |
| `SIGINT` (Ctrl-C) | PLANNED | Maps to SIGBREAKF_CTRL_C |
| `SIGCHLD` | OMITTED | No child process notification mechanism |
| `SIGPIPE` | OMITTED | No pipe signals |
| `SIGTSTP` / `SIGCONT` (job suspend/resume) | OMITTED | No job control signals |
| `kill` builtin | PARTIAL | Can signal AmigaOS processes with Break() |

## I/O and Redirection

| Feature | Status | Notes |
|---------|--------|-------|
| Basic redirection (`>`, `<`, `>>`) | PLANNED | Via dos.library Open/Close |
| Pipes (`\|`) | PLANNED | Via PIPE: device |
| Here documents (`<<`) | PLANNED | Via T: temp files |
| Here strings (`<<<`) | PLANNED | Via T: temp files |
| `/dev/null` | PLANNED | Maps to `NIL:` |
| `/dev/fd/N` | OMITTED | No fd filesystem |
| `/dev/tcp`, `/dev/udp` | OMITTED | No network pseudodevices |
| File descriptor manipulation (`3>&1`) | PARTIAL | Limited fd support |

## File System

| Feature | Status | Notes |
|---------|--------|-------|
| Unix paths (`/usr/bin/...`) | OMITTED | AmigaOS uses `Volume:path/file` |
| Symlinks | PARTIAL | AmigaOS 3.2.x has soft links |
| Hard links | PARTIAL | AmigaOS 3.2.x has hard links |
| File permissions (`chmod`) | STUB | AmigaOS protection bits differ from Unix |
| `stat()` / `fstat()` | PARTIAL | Mapped to `Examine()` / `ExamineFH()` |
| `.` and `..` directory entries | PARTIAL | AmigaOS has `/` for parent directory |

## Terminal / Line Editing

| Feature | Status | Notes |
|---------|--------|-------|
| readline | PLANNED | Will need console.device raw mode |
| History | PLANNED | |
| Tab completion | PLANNED | |
| Terminal size detection (`TIOCGWINSZ`) | PARTIAL | Via console.device query |
| `TERM` / termcap / terminfo | OMITTED | Not applicable — Amiga console only |

## Networking

| Feature | Status | Notes |
|---------|--------|-------|
| `/dev/tcp` / `/dev/udp` | OMITTED | |
| Network redirections | OMITTED | |
| Hostname commands | OMITTED | |

## Miscellaneous

| Feature | Status | Notes |
|---------|--------|-------|
| `select` (menu construct) | PLANNED | Pure bash logic, should work |
| Loadable builtins | OMITTED | Would require AmigaOS shared library mechanism |
| Locale (`LC_*`) | STUB | AmigaOS has locale.library but different model |
| `getpwnam` / user database | OMITTED | AmigaOS is single-user |
| `ulimit` | OMITTED | No resource limits |
| `times` | OMITTED | No process CPU accounting |
| Arrays | PLANNED | Pure bash internals |
| Associative arrays | PLANNED | Pure bash internals |
