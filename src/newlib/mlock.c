/* mlock.c - the lock around newlib's malloc family (libc/stdlib/mlock.c). newlib's own functions are empty and
 * leave the lock to the system: these are Sony's. The semaphore has one owner thread, which may take it again. */
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include <malloc.h>

#define NO_OWNER (-1)

static int __malloc_lock_owner = NO_OWNER;
static int call_count = 0;

void __malloc_lock(struct _reent *ptr)
{
  int thread = GetThreadId();

  if (__malloc_lock_owner == thread)
    {
      call_count++;
      return;
    }
  WaitSema (__sce_sema_id);
  __malloc_lock_owner = thread;
  call_count++;
}

void __malloc_unlock(struct _reent *ptr)
{
  if (--call_count == 0)
    {
      __malloc_lock_owner = NO_OWNER;
      SignalSema (__sce_sema_id);
    }
}
