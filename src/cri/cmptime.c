/* Compares two times given as fractions num/den: 1 when num1/den1 is not before num0/den0, 0 when it is,
 * by cross-multiplying in 64 bits. */
#include "dw4/cri/uty.h"

int UTY_CmpTime(int num0, int den0, int num1, int den1)
{
    long long time0 = (long long)num0 * den1;
    long long time1 = (long long)num1 * den0;

    if (time1 < time0) {
        return 0;
    }
    return 1;
}
