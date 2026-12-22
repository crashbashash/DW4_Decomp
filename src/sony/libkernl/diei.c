/* diei.c - turning interrupts off and on, reporting whether they were on. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libkernl.h"

typedef unsigned int u_int;

int DIntr(void)
{
    u_int eie;
    u_int stat;
    __asm__("mfc0 %0, $12" : "=r"(eie));
    eie &= SR_EIE;
    if (eie) {
        /* `di` can fail without a sign, so it is repeated until Status shows interrupts off */
        do {
            __asm__ volatile(".p2align 3\n"
                             "di\n"
                             "sync.p\n"
                             "mfc0 %0, $12" : "=r"(stat));
        } while (stat & SR_EIE);
    }
    return eie != 0;
}

int EIntr(void)
{
    u_int eie;
    GET_SR(eie);
    eie &= SR_EIE;
    __asm__("ei");
    return eie != 0;
}
