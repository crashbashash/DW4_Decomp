/* libgcc_config.h - how Sony's EE toolchain built libgcc: what GCC's makefile for MIPS puts in front of fp-bit.c.
 * Ours, not GCC's; every file here is compiled with it (-include), and with the L_ macro of the one routine an
 * object holds. */

/* one routine an object */
#define FINE_GRAINED_LIBRARIES
/* a little-endian machine: the sign is the last bit field */
#define FLOAT_BIT_ORDER_MISMATCH
/* the routines have the goFast library's names: dpadd, dpmul, litodp, ... */
#define US_SOFTWARE_GOFAST
/* a denormal counts as zero */
#define NO_DENORMALS
