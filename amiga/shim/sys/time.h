/* sys/time.h — AmigaOS compatibility shim */
/* AmigaOS devices/timer.h has struct timeval with different field names
   (tv_secs/tv_micro vs POSIX tv_sec/tv_usec). We provide POSIX names. */

#ifndef _AMIGA_SYS_TIME_H_
#define _AMIGA_SYS_TIME_H_

#include <time.h>

/* Prevent AmigaOS timeval from conflicting */
#ifndef _AMIGA_TIMEVAL_DEFINED
#define _AMIGA_TIMEVAL_DEFINED

struct timeval {
    long tv_sec;
    long tv_usec;
};

#endif

struct timezone {
    int tz_minuteswest;
    int tz_dsttime;
};

#ifndef USEC_PER_SEC
#define USEC_PER_SEC 1000000L
#endif

extern int amiga_gettimeofday(struct timeval *tv, struct timezone *tz);
#define gettimeofday amiga_gettimeofday

#endif
