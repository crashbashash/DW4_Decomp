#include "dw4/newlib/newlib_mallocr.h"
#include "dw4/newlib/newlib_stdio.h"

typedef struct __sFILE FILE;

void _malloc_stats_r(struct _reent *ptr)
{
    unsigned long local_max_total_mem;
    int local_sbrked_mem;
    struct mallinfo local_mallinfo;
    FILE *fp;

    __malloc_lock(ptr);
    __malloc_update_mallinfo();
    local_max_total_mem = max_total_mem;
    local_sbrked_mem = sbrked_mem;
    local_mallinfo = current_mallinfo;
    __malloc_unlock(ptr);

    fp = ptr->_stderr;
    fiprintf(fp, "max system bytes = %10u\n", (unsigned int)local_max_total_mem);
    fiprintf(fp, "system bytes     = %10u\n", (unsigned int)local_sbrked_mem);
    fiprintf(fp, "in use bytes     = %10u\n", (unsigned int)local_mallinfo.uordblks);
}
