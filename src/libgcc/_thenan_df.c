#include "dw4/support/dp_bit.h"

/* The not-a-number the double routines answer with when an operation has no result. */
const fp_number_type __thenan_df = {CLASS_SNAN, 0, 0, {(fractype)0}};
