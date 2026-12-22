#include "dw4/newlib/newlib_syscalls.h"
#include "dw4/sony/libkernl.h"

long _lseek_r(struct _reent *ptr, int fd, long offset, int whence)
{
    long ret;

    errno = 0;
    if ((ret = lseek(fd, offset, whence)) == -1 && errno != 0) {
        ptr->_errno = errno;
    }
    return ret;
}
