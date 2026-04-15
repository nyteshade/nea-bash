/* amiga_stubs.c -- Stub functions for unresolved symbols during linking */
/* These provide minimal implementations for features not yet ported. */

/* Do NOT include config.h here — it includes amiga_compat.h which
   remaps function names with #define macros. We need to define
   functions with their original names for the linker to find them. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* ================================================================== */
/* History library stubs — Phase 5 will use bash's lib/readline       */
/* ================================================================== */

/* History state */
int history_base = 1;
int history_length = 0;
int history_max_entries = 0;
int history_lines_read_from_file = 0;
int history_lines_written_to_file = 0;
int history_write_timestamps = 0;
char history_expansion_char = '!';
char history_subst_char = '^';
char history_comment_char = '\0';
char *history_search_delimiter_chars = (char *)0;
int history_quotes_inhibit_expansion = 0;
int history_quoting_state = 0;
int (*history_inhibit_expansion_function)() = (int (*)())0;

typedef struct _hist_entry {
    char *line;
    char *timestamp;
    void *data;
} HIST_ENTRY;

void using_history(void) { }
void add_history(const char *s) { }
void clear_history(void) { }
int history_is_stifled(void) { return 0; }
void stifle_history(int max) { }
void unstifle_history(void) { }
HIST_ENTRY *history_get(int which) { return (HIST_ENTRY *)0; }
int history_set_pos(int pos) { return 0; }
HIST_ENTRY *previous_history(void) { return (HIST_ENTRY *)0; }
int where_history(void) { return 0; }
HIST_ENTRY **history_list(void) { return (HIST_ENTRY **)0; }
void free_history_entry(HIST_ENTRY *entry) { }
HIST_ENTRY *remove_history(int which) { return (HIST_ENTRY *)0; }
HIST_ENTRY *replace_history_entry(int which, const char *line, void *data)
    { return (HIST_ENTRY *)0; }
void remove_history_range(int first, int last) { }
int history_expand(char *string, char **output)
{
    *output = (char *)malloc(strlen(string) + 1);
    if (*output) strcpy(*output, string);
    return 0;
}
char *history_get_time(HIST_ENTRY *entry) { return ""; }

int read_history(const char *fname) { return 0; }
int read_history_range(const char *fname, int from, int to) { return 0; }
int write_history(const char *fname) { return 0; }
int append_history(int nelements, const char *fname) { return 0; }
int history_truncate_file(const char *fname, int nlines) { return 0; }

/* ================================================================== */
/* Readline stubs — Phase 5                                            */
/* ================================================================== */

int rl_readline_state = 0;

char **rl_completion_matches(const char *text, void *func)
{
    return (char **)0;
}

char *rl_filename_completion_function(const char *text, int state)
{
    return (char *)0;
}

/* ================================================================== */
/* Programmable completion stubs                                       */
/* ================================================================== */

typedef struct compspec {
    int refcount;
} COMPSPEC;

void *pcomp_curcmd = (void *)0;
void *pcomp_curcs = (void *)0;
int pcomp_ind = 0;
char *pcomp_line = (char *)0;

COMPSPEC *compspec_create(void) { return (COMPSPEC *)0; }
void compspec_dispose(COMPSPEC *cs) { }
int gen_compspec_completions(void *cs, const char *cmd, const char *word,
                             int start, int end, int *foundp)
    { return 0; }
void pcomp_set_compspec_options(COMPSPEC *cs, int flags, int set) { }
void pcomp_set_readline_variables(int flags, int nval) { }
char **completions_to_stringlist(void *matches) { return (char **)0; }
char *bash_default_completion(const char *text, int start, int end,
                              int qc, int compflags)
    { return (char *)0; }
int progcomp_search(const char *cmd) { return 0; }
int progcomp_insert(const char *cmd, COMPSPEC *cs) { return 0; }
int progcomp_remove(const char *cmd) { return 0; }
void progcomp_flush(void) { }
void progcomp_walk(void *func) { }

/* ================================================================== */
/* Terminal control stubs                                              */
/* ================================================================== */

int ttgetattr(int fd, void *ttp) { return 0; }
int ttsetattr(int fd, void *ttp) { return 0; }
int ttfd_onechar(int fd, void *ttp) { return 0; }
int ttfd_noecho(int fd, void *ttp) { return 0; }
int ttfd_cbreak(int fd, void *ttp) { return 0; }
int shtimer_select(int nfds, void *r, void *w, void *e, void *timeout)
    { return 0; }
int zgetline(int fd, char **lineptr, int *n, int delim, int unbuf)
{
    return -1;
}

/* ================================================================== */
/* Signal stubs                                                        */
/* ================================================================== */

/* sys_siglist — array of signal name strings */
char *sys_siglist[20] = {
    "Unknown",    /* 0 */
    "Abort",      /* 1 - SIGABRT */
    "FPE",        /* 2 - SIGFPE */
    "Illegal",    /* 3 - SIGILL */
    "Interrupt",  /* 4 - SIGINT */
    "SegFault",   /* 5 - SIGSEGV */
    "Terminate",  /* 6 - SIGTERM */
    "Hangup",     /* 7 - SIGHUP */
    "Quit",       /* 8 - SIGQUIT */
    "Pipe",       /* 9 - SIGPIPE */
    "Alarm",      /* 10 - SIGALRM */
    "Child",      /* 11 - SIGCHLD */
    "Continue",   /* 12 - SIGCONT */
    "Stop",       /* 13 - SIGSTOP */
    "TTYStop",    /* 14 - SIGTSTP */
    "TTYIn",      /* 15 - SIGTTIN */
    "TTYOut",     /* 16 - SIGTTOU */
    "User1",      /* 17 - SIGUSR1 */
    "User2",      /* 18 - SIGUSR2 */
    "Winch"       /* 19 - SIGWINCH */
};

void initialize_siglist(void)
{
    /* Already initialized statically */
}

int sigblock(int mask) { return 0; }
int sigsetmask(int mask) { return 0; }

/* ================================================================== */
/* Misc stubs                                                          */
/* ================================================================== */

/* environ — SAS/C's __getenv uses the AmigaOS ENV: handler.
   Bash expects a char** environ array. We provide a minimal
   empty one that bash will populate via make_env_array_from_var_list. */
char *amiga_empty_env[] = { (char *)0 };
char **environ = amiga_empty_env;

/* alloca — C implementation for SAS/C (stack-based) */
/* SAS/C has no alloca; we use malloc as a rough substitute.
   This leaks, but bash's unwind_protect should free. */
void *alloca(unsigned int size)
{
    return malloc(size);
}

/* alarm — set a timer. Stub for now. */
unsigned int alarm(unsigned int seconds)
{
    return 0;
}

/* falarm — fractional alarm. Stub. */
unsigned int falarm(unsigned int secs, unsigned int usecs)
{
    return 0;
}

/* fchmod — change mode of open file. Stub. */
int fchmod(int fd, int mode)
{
    return 0;
}

/* fpurge — purge a stream. Stub. */
int fpurge(void *stream)
{
    return 0;
}

/* S_ISBLK, S_ISCHR — stat mode test functions */
/* SAS/C defines these as macros in some cases but they're missing as functions */
int S_ISBLK(int mode) { return 0; }  /* No block devices on AmigaOS */
int S_ISCHR(int mode) { return 0; }  /* No char devices in Unix sense */

/* sh_modcase — modify case of string */
char *sh_modcase(const char *s, const char *pat, int op)
{
    char *ret;
    int i;

    ret = (char *)malloc(strlen(s) + 1);
    if (!ret) return (char *)0;
    strcpy(ret, s);

    for (i = 0; ret[i]; i++) {
        if (op == 1) {  /* upcase */
            if (ret[i] >= 'a' && ret[i] <= 'z')
                ret[i] -= 32;
        } else if (op == 2) {  /* downcase */
            if (ret[i] >= 'A' && ret[i] <= 'Z')
                ret[i] += 32;
        }
    }
    return ret;
}

/* sh_strvis — make string visible (escape non-printable chars) */
char *sh_strvis(const char *s)
{
    char *ret;

    if (!s) return (char *)0;
    ret = (char *)malloc(strlen(s) * 4 + 1);
    if (!ret) return (char *)0;
    strcpy(ret, s);  /* Simple copy for now */
    return ret;
}

/* fmtumax — format uintmax_t value */
char *fmtumax(unsigned long v, int base, char *buf, int len, int flags)
{
    if (!buf) return (char *)0;
    sprintf(buf, "%lu", v);
    return buf;
}

/* __ — gettext/NLS translation stub. Returns string as-is. */
char *__(const char *s)
{
    return (char *)s;
}
