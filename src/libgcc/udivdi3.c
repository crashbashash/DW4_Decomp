#include "dw4/support/libgcc_clz_tab.h"
#include "dw4/support/libgcc_longlong.h"
#include "dw4/support/softfloat.h"

UDWtype __udivdi3(UDWtype n, UDWtype d)
{
    return __udivmoddi4(n, d, (UDWtype *) 0);
}
