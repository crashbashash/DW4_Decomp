/* limits.h - stands in for EE GCC 2.96's own header: `long` has 64 bits. */
#ifndef _LIMITS_H
#define _LIMITS_H

#define CHAR_BIT 8
#define CHAR_MAX 127
#define INT_MIN (-INT_MAX - 1)
#define INT_MAX 2147483647
#define UINT_MAX (INT_MAX * 2U + 1)
#define LONG_MIN (-LONG_MAX - 1L)
#define LONG_MAX 9223372036854775807L
#define ULONG_MAX (LONG_MAX * 2UL + 1)

#endif
