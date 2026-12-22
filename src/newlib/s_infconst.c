/* s_infconst.c - libm's infinity, as the two words of an IEEE double. The file has no code. */
#include "dw4/newlib/newlib_dmath.h"

const union __dmath __infinity[1] = { { { 0, 0x7ff00000 } } };
