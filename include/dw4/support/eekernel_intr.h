/* eekernel_intr.h - turning interrupts on and off in place, where DIntr and EIntr would be a call. */
#ifndef DW4_SUPPORT_EEKERNEL_INTR_H
#define DW4_SUPPORT_EEKERNEL_INTR_H

#include "dw4/sony/eeregs.h"

static __inline__ void EI(void)
{
    __asm__("ei");
}

/* `di` can fail without a sign, so it is repeated until Status shows interrupts off */
static __inline__ void DI(void)
{
    unsigned int status;
    do {
        __asm__(".p2align 3");
        __asm__("di");
        __asm__("sync.p");
        GET_SR(status);
    } while (status & SR_EIE);
}

#endif
