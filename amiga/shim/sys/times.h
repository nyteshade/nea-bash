/* sys/times.h — AmigaOS stub */

#ifndef _AMIGA_SYS_TIMES_H_
#define _AMIGA_SYS_TIMES_H_

#include <time.h>

struct tms {
    clock_t tms_utime;
    clock_t tms_stime;
    clock_t tms_cutime;
    clock_t tms_cstime;
};

extern clock_t amiga_times(struct tms *buf);
#define times amiga_times

#endif
