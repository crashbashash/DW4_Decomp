/* newlib's locale and multibyte conversion (libc/locale, libc/stdlib/mbtowc_r.c) as vfprintf uses them. */
#ifndef DW4_NEWLIB_LOCALE_H
#define DW4_NEWLIB_LOCALE_H

#include "dw4/newlib/newlib_reent.h"

struct lconv {
    char *decimal_point;
    char *thousands_sep;
    char *grouping;
    char *int_curr_symbol;
    char *currency_symbol;
    char *mon_decimal_point;
    char *mon_thousands_sep;
    char *mon_grouping;
    char *positive_sign;
    char *negative_sign;
    char int_frac_digits;
    char frac_digits;
    char p_cs_precedes;
    char p_sep_by_space;
    char n_cs_precedes;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
};

extern int __mb_cur_max;
struct lconv *localeconv(void);
int _mbtowc_r(struct _reent *, int *, const char *, unsigned int, int *);

#endif
