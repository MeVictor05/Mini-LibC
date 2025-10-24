// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	if (open(path, NULL) < 0) {
		return -1;
	}
	close(path, NULL);
	long a = syscall(__NR_stat, path, buf);
	if(a < 0) {
		errno -a;
		return -1;
	}
	return a;
}
