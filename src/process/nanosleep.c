#include <time.h>
#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>


int nanosleep(const struct timespec *duration, struct timespec *rem)
{
    int a = syscall(__NR_nanosleep, duration, rem);
    if (a < 0) {
        errno = -a;
        return -1;
    }
    return a;
}
