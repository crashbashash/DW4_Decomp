/* realloc.c - newlib's realloc (libc/stdlib/realloc.c). Sony changed it: it holds the malloc lock around
 * _realloc_r, which takes the lock again for itself. */
#include <malloc.h>
#include <reent.h>
#include <stdlib.h>

void *realloc(void *ap, size_t nbytes)
{
  void *mem;

  __malloc_lock (_REENT);
  mem = _realloc_r (_REENT, ap, nbytes);
  __malloc_unlock (_REENT);
  return mem;
}
