/* pwd.h — AmigaOS stub for password database */
/* AmigaOS is single-user, so we provide minimal stubs. */

#ifndef _AMIGA_PWD_H_
#define _AMIGA_PWD_H_

struct passwd {
    char *pw_name;
    char *pw_passwd;
    int  pw_uid;
    int  pw_gid;
    char *pw_gecos;
    char *pw_dir;
    char *pw_shell;
};

/* Always returns a static struct for the single Amiga user */
extern struct passwd *amiga_getpwuid(int uid);
extern struct passwd *amiga_getpwnam(const char *name);
extern struct passwd *amiga_getpwent(void);
extern void amiga_setpwent(void);
extern void amiga_endpwent(void);

#define getpwuid amiga_getpwuid
#define getpwnam amiga_getpwnam
#define getpwent amiga_getpwent
#define setpwent amiga_setpwent
#define endpwent amiga_endpwent

#endif
