/* grp.h — AmigaOS stub for group database */

#ifndef _AMIGA_GRP_H_
#define _AMIGA_GRP_H_

struct group {
    char  *gr_name;
    char  *gr_passwd;
    int   gr_gid;
    char  **gr_mem;
};

extern struct group *amiga_getgrgid(int gid);
extern struct group *amiga_getgrnam(const char *name);

#define getgrgid amiga_getgrgid
#define getgrnam amiga_getgrnam

#endif
