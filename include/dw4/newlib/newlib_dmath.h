/* the two views of a double libm and strtod build constants from */
#ifndef DW4_NEWLIB_DMATH_H
#define DW4_NEWLIB_DMATH_H

typedef unsigned int __uint32_t;
union __dmath
{
  __uint32_t i[2];
  double d;
};
extern const union __dmath __infinity[];

#endif
