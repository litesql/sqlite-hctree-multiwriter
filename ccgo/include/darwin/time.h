#ifndef _MW_DARWIN_TIME_H
#define _MW_DARWIN_TIME_H

#include <stddef.h>
#include <sys/types.h>

#ifndef _MW_DARWIN_TIMESPEC_DEFINED
#define _MW_DARWIN_TIMESPEC_DEFINED
struct timespec {
    time_t tv_sec;
    long   tv_nsec;
};
#endif

#define CLOCK_REALTIME  0
#define CLOCK_MONOTONIC 6

int clock_gettime(clockid_t clk_id, struct timespec *tp);
int nanosleep(const struct timespec *rqtp, struct timespec *rmtp);
time_t time(time_t *tloc);

#endif
