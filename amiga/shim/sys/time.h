/* sys/time.h — AmigaOS stub */

#ifndef _AMIGA_SYS_TIME_H_
#define _AMIGA_SYS_TIME_H_

#include <time.h>

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct timezone {
    int tz_minuteswest;
    int tz_dsttime;
};

extern int amiga_gettimeofday(struct timeval *tv, struct timezone *tz);
#define gettimeofday amiga_gettimeofday

#endif
