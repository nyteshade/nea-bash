/* sgtty.h — AmigaOS stub for old-style terminal control */

#ifndef _AMIGA_SGTTY_H_
#define _AMIGA_SGTTY_H_

struct sgttyb {
    char sg_ispeed;
    char sg_ospeed;
    char sg_erase;
    char sg_kill;
    int  sg_flags;
};

#endif
