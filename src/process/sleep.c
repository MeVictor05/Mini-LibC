#include <time.h>
#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

unsigned int sleep(unsigned int sec)
{
    const struct timespec dur = {sec, 0};
    int a = nanosleep(&dur, NULL);
    if (a < 0) {
        errno = -a;
        return -1;
    }
    return a;
}
