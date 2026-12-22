/* eekernel_gp.h - reading and setting $gp, the small-data base register. A library that calls a program's handler sets
 * the $gp the handler was registered with, and puts its own back afterwards. */
#ifndef DW4_SUPPORT_EEKERNEL_GP_H
#define DW4_SUPPORT_EEKERNEL_GP_H

static __inline__ void *GetGp(void)
{
    void *gp;
    __asm__ volatile("move %0, $28" : "=r"(gp) : : "memory");
    return gp;
}

/* returns the $gp it replaces */
static __inline__ void *SetGp(void *gp)
{
    void *old;
    __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

#endif
