/* p2semaphore.h - the renderer's blocking waits (C++ only). */
#ifndef DW4_P2_P2SEMAPHORE_H
#define DW4_P2_P2SEMAPHORE_H

#include "dw4/support/eekernel.h"
#include "dw4/p2/p2core.h"

inline int p2GetSemaId(const int &sema) {
    return sema;
}

/* Waits on `sema`; p2BlockedSema names it meanwhile. */
inline void p2BlockOnSema(int &sema) {
    p2BlockedSema = p2GetSemaId(sema);
    WaitSema(sema);
    p2BlockedSema = -1;
}

/* Signals `sema` from an interrupt handler unless its count is at its limit already. */
inline void p2SignalSemaFromHandler(const int &sema) {
    struct SemaParam status;

    iReferSemaStatus(sema, &status);
    if (status.currentCount != status.maxCount) {
        iSignalSema(sema);
    }
}

#endif
