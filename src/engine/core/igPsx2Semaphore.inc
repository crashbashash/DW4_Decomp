extern "C" {
#include "dw4/support/eekernel.h"
}
#include "dw4/sony/libkernl.h"

extern "C" int iPollSema(int);

namespace Gap {
namespace Core {

igResult igPsx2Semaphore::setInitialResourceCount(unsigned int initCount)
{
    if (_semaID == -1) {
        _initCount = initCount;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

unsigned int igPsx2Semaphore::getInitialResourceCount() const
{
    return _initCount;
}

igResult igPsx2Semaphore::setMaxResourceCount(unsigned int maxCount)
{
    if (_semaID == -1) {
        _maxCount = maxCount;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

unsigned int igPsx2Semaphore::getMaxResourceCount() const
{
    return _maxCount;
}

unsigned int igPsx2Semaphore::getCurrentResourceCount() const
{
    if (_semaID < 0) {
        return _initCount;
    }
    SemaParam status;
    ReferSemaStatus(_semaID, &status);
    return status.currentCount;
}

igResult igPsx2Semaphore::activate()
{
    if (_semaID != -1) {
        return g_resultFailure;
    }
    SemaParam param;
    char *cursor = (char *)&param;
    unsigned int remaining = 0x18;
    if (cursor != 0) {
        do {
            *cursor = 0;
            remaining -= 1;
            cursor += 1;
        } while (remaining != 0);
    }
    param.maxCount = _maxCount;
    param.initCount = _initCount;
    _semaID = CreateSema(&param);
    if (_semaID < 0) {
        _semaID = -1;
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igPsx2Semaphore::deactivate()
{
    int status = _semaID;
    if (status == -1) {
        return g_resultFailure;
    }
    status = DeleteSema(status);
    _semaID = -1;
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}
}
}

/* The EE's interrupt-enable state: Status.IE (bit 0) masked by Status.EIE (bit 16, shifted down onto it).
 * Bit 0 of the result is set while interrupts are enabled, that is, outside an interrupt handler.
 *
 * The statement is `volatile`, as Sony's Status reads are, and names its registers. The compiler skips its
 * peephole pass for the block that holds a `volatile` asm statement, so in both callers the conversion to
 * `bool` keeps both of its `xori 1` and its `andi 0xff`, and the receiver is read through its saved copy
 * (docs/engine/understanding-shapes.md has the compiler's side). */
static inline int interruptEnableStatus(void) {
    int status;
    __asm__ volatile("mfc0 $5, $12\n\tsrl $6, $5, 16\n\tand $5, $5, $6\n\tmove %0, $5" : "=r"(status));
    return status;
}

namespace Gap {
namespace Core {

/* A thread signals through the kernel call; an interrupt handler uses the interrupt-safe call, and only while the
 * count is below the maximum. */
igResult igPsx2Semaphore::releaseResource()
{
    const igPsx2Semaphore *semaphore = this;  /* matching construct: the later reads go through a const view, which keeps its own register */
    int status = _semaID;
    bool interruptsEnabled = interruptEnableStatus() & 1;
    if (semaphore->_semaID == -1) {
        return g_resultFailure;
    }
    if (interruptsEnabled) {
        status = SignalSema(semaphore->_semaID);
    } else {
        SemaParam counts;
        iReferSemaStatus(semaphore->_semaID, &counts);
        if (counts.currentCount != counts.maxCount) {
            status = iSignalSema(semaphore->_semaID);
        }
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

igResult igPsx2Semaphore::releaseResourceFromInterrupt()
{
    int semaId = _semaID;
    if (semaId == -1) {
        return g_resultFailure;
    }
    return iSignalSema(semaId) >= 0 ? g_resultSuccess : g_resultFailure;
}

/* A thread waits (inside a stopping point, so the thread manager can suspend it) or polls; an interrupt handler
 * polls with the interrupt-safe call, whose result is not kept. */
igResult igPsx2Semaphore::obtainResource(bool block)
{
    const igPsx2Semaphore *semaphore = this;  /* matching construct: the const view, as in releaseResource */
    int status = _semaID;
    bool interruptsEnabled = interruptEnableStatus() & 1;
    if (semaphore->_semaID == -1) {
        return g_resultFailure;
    }
    if (interruptsEnabled) {
        if (block) {
            igPsx2Thread *thread = (igPsx2Thread *)igThreadManager::getThreadManager()->getCallingThread();
            thread->enterStoppingPoint();
            status = WaitSema(semaphore->_semaID);
            thread->leaveStoppingPoint();
        } else {
            status = PollSema(semaphore->_semaID);
        }
    } else {
        SemaParam counts;
        iReferSemaStatus(semaphore->_semaID, &counts);
        if (counts.currentCount != counts.maxCount) {
            iPollSema(semaphore->_semaID);
        }
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

igResult igPsx2Semaphore::obtainResourcePseudoBlocking()
{
    int semaId = _semaID;
    if (semaId == -1) {
        return g_resultFailure;
    }
    return WaitSema(semaId) >= 0 ? g_resultSuccess : g_resultFailure;
}

igResult igPsx2Semaphore::obtainResourceFromInterrupt()
{
    if (_semaID == -1) {
        return g_resultFailure;
    }
    return iPollSema(_semaID) >= 0 ? g_resultSuccess : g_resultFailure;
}
}
}
