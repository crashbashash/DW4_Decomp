/* newlib_config.h - how Sony's EE toolchain configured newlib: what its build passed on the compiler's command
 * line, read back from the game's code. Ours, not newlib's; every file here is compiled with it (-include). */
#define _COMPILING_NEWLIB

/* the library calls read, write, close, sbrk, ... under their plain names */
#define MISSING_SYSCALL_NAMES

/* long double is double, and printf has no code for it */
#define _NO_LONGDBL

/* malloc: `long` has 64 bits and size_t 32; blocks lie on quadwords */
#define INTERNAL_NEWLIB
#define SIZE_T_SMALLER_THAN_LONG
#define MALLOC_ALIGNMENT 16

/* the public maths functions return what the __ieee754_ functions compute, without setting errno */
#define _IEEE_LIBM

/* the EE's float has no infinities, NaNs or denormals */
#define _FLT_LARGEST_EXPONENT_IS_NORMAL
#define _FLT_NO_DENORMALS
