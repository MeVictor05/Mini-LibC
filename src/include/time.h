/* SPDX-License-Identifier: BSD-3-Clause */

#ifndef __TIME_H__
#define __TIME_H__1

#include <internal/types.h>
#include <internal/syscall.h>

struct timespec {
    long sec;
    long nsec;
};

unsigned int sleep(unsigned int sec);
int nanosleep(const struct timespec *duration, struct timespec *rem);

#endif
