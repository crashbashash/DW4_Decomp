/* calloc.c - newlib's calloc (libc/stdlib/calloc.c). Sony changed it: it holds the malloc lock around _calloc_r,
 * which takes the lock again for itself. */
#include <malloc.h>
#include <reent.h>
#include <stdlib.h>

void *calloc(size_t n, size_t size)
{
  void *mem;

  __malloc_lock (_REENT);
  mem = _calloc_r (_REENT, n, size);
  __malloc_unlock (_REENT);
  return mem;
}
