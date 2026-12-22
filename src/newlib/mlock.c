#include "dw4/support/eekernel.h"
#include "dw4/newlib/newlib_mallocr.h"
#include "dw4/sony/libkernl.h"

static int __malloc_lock_owner = -1;
static int call_count = 0;

void __malloc_lock(struct _reent *ptr)
{
    int thread = GetThreadId();

    if (__malloc_lock_owner == thread) {
        call_count++;
        return;
    }
    WaitSema(__sce_sema_id);
    __malloc_lock_owner = thread;
    call_count++;
}

void __malloc_unlock(struct _reent *ptr)
{
    if (--call_count == 0) {
        __malloc_lock_owner = -1;
        SignalSema(__sce_sema_id);
    }
}
