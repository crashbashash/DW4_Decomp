#include "dw4/newlib/newlib_reent.h"
#include <limits.h>
#include <string.h>
#include "dw4/newlib/newlib_locale.h"

int __mb_cur_max = 1;

static const struct lconv lconv = {
    ".", "", "", "", "", "", "", "", "", "",
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
};

char *_setlocale_r(struct _reent *ptr, int category, const char *locale)
{
    if (locale) {
        if (strcmp(locale, "C") && strcmp(locale, "")) {
            return 0;
        }
        ptr->_current_category = category;
        ptr->_current_locale = locale;
    }
    return "C";
}

struct lconv *_localeconv_r(struct _reent *ptr)
{
    return (struct lconv *)&lconv;
}

char *setlocale(int category, const char *locale)
{
    return _setlocale_r(_REENT, category, locale);
}

struct lconv *localeconv(void)
{
    return _localeconv_r(_REENT);
}
