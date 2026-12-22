/* environ.c - the environment of a program that was given none. The file has no code. */
#include "dw4/newlib/newlib_env.h"

static char *__env[1] = { 0 };
char **environ = __env;
