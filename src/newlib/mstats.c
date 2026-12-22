#include "dw4/newlib/newlib_mallocr.h"
#include "dw4/newlib/newlib_stdio.h"

struct mallinfo mallinfo(void)
{
    return _mallinfo_r(_REENT);
}

void malloc_stats(void)
{
    _malloc_stats_r(_REENT);
}

int mallopt(int param, int value)
{
    return _mallopt_r(_REENT, param, value);
}

void _mstats_r(struct _reent *ptr, char *s)
{
    fiprintf(ptr->_stderr, "Memory allocation statistics %s\n", s);
    _malloc_stats_r(ptr);
}

void mstats(char *s)
{
    _mstats_r(_REENT, s);
}
