/* builtext.h -- Declarations for builtins (generated for AmigaOS port). */

#if !defined (__BUILTEXT_H__)
#define __BUILTEXT_H__

#include "stdc.h"

/* builtin function declarations */
extern int alias_builtin PARAMS((WORD_LIST *));
extern int bg_builtin PARAMS((WORD_LIST *));
extern int bind_builtin PARAMS((WORD_LIST *));
extern int break_builtin PARAMS((WORD_LIST *));
extern int builtin_builtin PARAMS((WORD_LIST *));
extern int caller_builtin PARAMS((WORD_LIST *));
extern int cd_builtin PARAMS((WORD_LIST *));
extern int colon_builtin PARAMS((WORD_LIST *));
extern int command_builtin PARAMS((WORD_LIST *));
extern int compgen_builtin PARAMS((WORD_LIST *));
extern int complete_builtin PARAMS((WORD_LIST *));
extern int compopt_builtin PARAMS((WORD_LIST *));
extern int continue_builtin PARAMS((WORD_LIST *));
extern int declare_builtin PARAMS((WORD_LIST *));
extern int dirs_builtin PARAMS((WORD_LIST *));
extern int disown_builtin PARAMS((WORD_LIST *));
extern int echo_builtin PARAMS((WORD_LIST *));
extern int enable_builtin PARAMS((WORD_LIST *));
extern int eval_builtin PARAMS((WORD_LIST *));
extern int exec_builtin PARAMS((WORD_LIST *));
extern int exit_builtin PARAMS((WORD_LIST *));
extern int export_builtin PARAMS((WORD_LIST *));
extern int false_builtin PARAMS((WORD_LIST *));
extern int fc_builtin PARAMS((WORD_LIST *));
extern int fg_builtin PARAMS((WORD_LIST *));
extern int getopts_builtin PARAMS((WORD_LIST *));
extern int hash_builtin PARAMS((WORD_LIST *));
extern int help_builtin PARAMS((WORD_LIST *));
extern int history_builtin PARAMS((WORD_LIST *));
extern int jobs_builtin PARAMS((WORD_LIST *));
extern int kill_builtin PARAMS((WORD_LIST *));
extern int let_builtin PARAMS((WORD_LIST *));
extern int local_builtin PARAMS((WORD_LIST *));
extern int logout_builtin PARAMS((WORD_LIST *));
extern int mapfile_builtin PARAMS((WORD_LIST *));
extern int popd_builtin PARAMS((WORD_LIST *));
extern int printf_builtin PARAMS((WORD_LIST *));
extern int pushd_builtin PARAMS((WORD_LIST *));
extern int pwd_builtin PARAMS((WORD_LIST *));
extern int read_builtin PARAMS((WORD_LIST *));
extern int readonly_builtin PARAMS((WORD_LIST *));
extern int return_builtin PARAMS((WORD_LIST *));
extern int set_builtin PARAMS((WORD_LIST *));
extern int shift_builtin PARAMS((WORD_LIST *));
extern int shopt_builtin PARAMS((WORD_LIST *));
extern int source_builtin PARAMS((WORD_LIST *));
extern int suspend_builtin PARAMS((WORD_LIST *));
extern int test_builtin PARAMS((WORD_LIST *));
extern int times_builtin PARAMS((WORD_LIST *));
extern int trap_builtin PARAMS((WORD_LIST *));
extern int type_builtin PARAMS((WORD_LIST *));
extern int ulimit_builtin PARAMS((WORD_LIST *));
extern int umask_builtin PARAMS((WORD_LIST *));
extern int unalias_builtin PARAMS((WORD_LIST *));
extern int unset_builtin PARAMS((WORD_LIST *));
extern int wait_builtin PARAMS((WORD_LIST *));

/* structures and arrays */
extern struct builtin static_shell_builtins[];
extern struct builtin *shell_builtins;
extern int num_shell_builtins;

/* builtins common functions */
extern char *this_command_name;
extern int check_jobs_at_exit;
extern void set_dollar_vars_unchanged PARAMS((void));
extern void set_dollar_vars_changed PARAMS((void));

#endif /* __BUILTEXT_H__ */
