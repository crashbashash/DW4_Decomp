/* newlib_stdio.h - what CRI's files use of newlib's stdarg.h and stdio.h, with EE GCC's va_list. */
#ifndef DW4_NEWLIB_NEWLIB_STDIO_H
#define DW4_NEWLIB_NEWLIB_STDIO_H

typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_stdarg_start((ap), (last))
#define va_end(ap) __builtin_va_end(ap)

int vsprintf(char *, const char *, va_list);

#endif
