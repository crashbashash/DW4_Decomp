/* impure.c - the one reentrancy context of a program without threads, which _impure_ptr starts at.
   The file has no code. */
#include "dw4/newlib/newlib_reent.h"

static struct _reent impure_data = {
    0, &impure_data.__sf[0], &impure_data.__sf[1], &impure_data.__sf[2],
    0, "", 0, "C",
    0, NULL, NULL, 0, NULL, NULL,
    0, NULL,
    { { 0, NULL, "", { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 0, 1 } },
};
struct _reent *_impure_ptr = &impure_data;
