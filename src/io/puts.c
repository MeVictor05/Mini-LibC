#include <internal/io.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

int puts(char *str)
{
    int a = syscall(__NR_write, 1 , str, strlen(str));
    if (a < 0) {
        errno = -a;
        return -1;
    }
    syscall(__NR_write, 1 , "\n", 1);
    return a;
}
