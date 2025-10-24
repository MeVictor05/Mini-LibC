// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	long a = syscall(__NR_fstat, fd, st);
	if(a < 0) {
		errno = -a;
		return -1;
	}
	return a;
	return -1;
}
