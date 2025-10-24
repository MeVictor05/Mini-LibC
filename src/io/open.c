// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	int a;
	if (flags & O_CREAT)
        a = syscall(__NR_open, filename, flags, 0644);
	else
		a = syscall(__NR_open, filename, flags);

	if(a < 0) {
		errno = -a;
		return -1;
	}

	return a;
}
