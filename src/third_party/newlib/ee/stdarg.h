/* stdarg.h - stands in for EE GCC 2.96's own header. */
#ifndef _STDARG_H
#define _STDARG_H

typedef __builtin_va_list __gnuc_va_list;
typedef __gnuc_va_list va_list;

#define va_start(list, last) __builtin_stdarg_start((list), last)
#define va_arg __builtin_va_arg
#define va_end __builtin_va_end

#endif
