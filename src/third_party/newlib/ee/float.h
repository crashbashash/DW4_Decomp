/* float.h - stands in for EE GCC 2.96's own header: `double` is IEEE's, computed in software. */
#ifndef _FLOAT_H
#define _FLOAT_H

/* the EE rounds towards zero */
#define FLT_ROUNDS 0

#define FLT_RADIX 2

#define DBL_DIG 15
#define DBL_MAX_EXP 1024
#define DBL_MAX_10_EXP 308

#endif
