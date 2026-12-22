/* malloc.c - newlib's malloc and free (libc/stdlib/malloc.c). Sony changed them: they hold the malloc lock around
 * _malloc_r and _free_r, which take the lock again for themselves. */
#include <malloc.h>
#include <reent.h>
#include <stdlib.h>

void *malloc(size_t nbytes)		/* get a block */
{
  void *mem;

  __malloc_lock (_REENT);
  mem = _malloc_r (_REENT, nbytes);
  __malloc_unlock (_REENT);
  return mem;
}

void free(void *aptr)
{
  __malloc_lock (_REENT);
  _free_r (_REENT, aptr);
  __malloc_unlock (_REENT);
}
