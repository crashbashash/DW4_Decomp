/* intr.c - libkernl's INTC and DMAC interrupt-mask calls: the thread versions mask interrupts
 * around the kernel call, the i- versions are for handlers, which already run masked. Each ends
 * with a sync so the mask write is done before the caller goes on. */

#include "dw4/sony/eeregs.h"
#include "dw4/sony/libkernl.h"

typedef unsigned int u_int;

int _EnableIntc(int cause);
int _DisableIntc(int cause);
int _EnableDmac(int channel);
int _DisableDmac(int channel);
int _iEnableIntc(int cause);
int _iDisableIntc(int cause);
int _iEnableDmac(int channel);
int _iDisableDmac(int channel);

int QueryIntrContext(void)
{
    u_int stat;
    __asm__("mfc0 %0, $12" : "=r"(stat));
    return !(stat & SR_IE);
}

/* `enabled`: whether interrupts were on, and so have to come on again. */
int DisableIntc(int cause)
{
    u_int enabled;
    int result;
    GET_SR(enabled);
    enabled &= SR_EIE;
    if (enabled) DIntr();
    result = _DisableIntc(cause);
    __asm__("sync");
    if (enabled) EIntr();
    return result;
}

int EnableIntc(int cause)
{
    u_int enabled;
    int result;
    GET_SR(enabled);
    enabled &= SR_EIE;
    if (enabled) DIntr();
    result = _EnableIntc(cause);
    __asm__("sync");
    if (enabled) EIntr();
    return result;
}

int DisableDmac(int channel)
{
    u_int enabled;
    int result;
    GET_SR(enabled);
    enabled &= SR_EIE;
    if (enabled) DIntr();
    result = _DisableDmac(channel);
    __asm__("sync");
    if (enabled) EIntr();
    return result;
}

int EnableDmac(int channel)
{
    u_int enabled;
    int result;
    GET_SR(enabled);
    enabled &= SR_EIE;
    if (enabled) DIntr();
    result = _EnableDmac(channel);
    __asm__("sync");
    if (enabled) EIntr();
    return result;
}

void iEnableIntc(int cause)
{
    _iEnableIntc(cause);
    __asm__("sync");
}

void iDisableIntc(int cause)
{
    _iDisableIntc(cause);
    __asm__("sync");
}

void iEnableDmac(int channel)
{
    _iEnableDmac(channel);
    __asm__("sync");
}

void iDisableDmac(int channel)
{
    _iDisableDmac(channel);
    __asm__("sync");
}
