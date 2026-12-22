extern "C" {
#include "dw4/support/eekernel.h"
}
#include "dw4/sony/libkernl.h"
#include "dw4/p2/p2timer.h"

extern "C" int iResumeThread(int);
extern "C" int iChangeThreadPriority(int, int);

#pragma cplusplus off
/* matching construct: hand search — the thread pointer is the argument's low word widened to 64 bits and never narrowed
 * again. A call without a prototype is the only form found that passes a 64-bit value as a pointer unconverted. */
static inline struct igPsx2Thread *threadFromArgument(thread)
struct igPsx2Thread *thread;
{
    return thread;
}
#pragma cplusplus reset

namespace Gap {
namespace Core {

/* Where the kernel starts every thread, with its igPsx2Thread as the argument: runs the thread's function, keeps the
 * result and retires the thread. */
void igPsx2Thread::threadEntry(void *argument)
{
    igPsx2Thread *thread = (igPsx2Thread *)threadFromArgument((unsigned long)(unsigned int)argument);

    thread->_result = thread->_function(thread->_arg);
    ((igPsx2ThreadManager *)igThreadManager::_ThreadManager)->finishThread(thread);
}

bool igPsx2Thread::isEqual(igThread *thread) const
{
    return _threadID == ((igPsx2Thread *)thread)->_threadID;
}

void igPsx2Thread::initDefaults()
{
    _stack = mallocAligned(_stackSize, getRequiredStackAlignment());
    _threadDoneSema->setInitialResourceCount(0);
}

void igPsx2Thread::setThreadToCurrent()
{
    _threadID = GetThreadId();
    free(_stack);
    _stack = 0;
}

igResult igPsx2Thread::join(igThread *thread)
{
    igPsx2Thread *psx2Thread = (igPsx2Thread *)thread;
    igResult waited = psx2Thread->_threadDoneSema->obtainResource(true);
    igResult signalled = psx2Thread->_threadDoneSema->releaseResource();
    if (psx2Thread->_threadID != -1) {
        while (ReferThreadStatus(psx2Thread->_threadID, 0) != 0x10) {
            p2SleepMilliseconds(1);
        }
    }
    return g_resultSuccess;
}

igResult igPsx2Thread::internalSleep(unsigned long long nanoseconds)
{
    if (igPsx2LongTimer::_initialized) {
        p2SleepMilliseconds((int)(nanoseconds / 1000000));
        return g_resultSuccess;
    }
    return g_resultFailure;
}

void igPsx2Thread::internalExitThread(void *returnValue)
{
    if (!_isMaster) {
        finish(returnValue);
    }
}

igResult igPsx2Thread::waitForWakeup()
{
    SleepThread();
    return g_resultSuccess;
}

igResult igPsx2Thread::terminate()
{
    if (_isMaster) {
        return g_resultFailure;
    }
    if (_isDeferred && !_atStoppingPoint) {
        _stopRequested = true;
        return g_resultSuccess;
    }
    if (_threadID == GetThreadId()) {
        finish(0);
    }
    igThreadManager::_ThreadManager->removeThread(this);
    int id = _threadID;
    int status = TerminateThread(getThreadID());
    _threadID = -1;
    igResult signalled = _threadDoneSema->releaseResource();
    release();
    DeleteThread(id);
    return status < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::wakeup()
{
    return WakeupThread(_threadID) < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::suspend()
{
    return SuspendThread(_threadID) < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::resume()
{
    return ResumeThread(_threadID) < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::setPriority(int priority)
{
    if (igThread::setPriority(priority) != g_resultSuccess) {
        return g_resultFailure;
    }
    if (_threadID != -1) {
        return ChangeThreadPriority(_threadID, _priority / 2) < 0 ? g_resultFailure : g_resultSuccess;
    }
    return g_resultSuccess;
}
}
}

/* The thread's const id getter. A read through it is a `const int` read, which is not merged with
 * a plain read of the field: terminate() loads the id once for its saved copy and once for the call. */
namespace Gap {
namespace Core {

igResult igPsx2Thread::terminateFromInterrupt()
{
    if (_isMaster) {
        return g_resultFailure;
    }
    if (_isDeferred && !_atStoppingPoint) {
        _stopRequested = true;
        return g_resultSuccess;
    }
    if (_threadID == GetThreadId()) {
        finish(0);
    }
    igThreadManager::_ThreadManager->removeThread(this);
    int id = _threadID;
    int status = TerminateThread(getThreadID());
    _threadID = -1;
    igResult signalled = _threadDoneSema->releaseResource();
    release();
    DeleteThread(id);
    return status < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::wakeupFromInterrupt()
{
    return iWakeupThread(_threadID) < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::suspendFromInterrupt()
{
    return iSuspendThread(_threadID) < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::resumeFromInterrupt()
{
    return iResumeThread(_threadID) < 0 ? g_resultFailure : g_resultSuccess;
}

igResult igPsx2Thread::setPriorityFromInterrupt(int priority)
{
    if (igThread::setPriority(priority) != g_resultSuccess) {
        return g_resultFailure;
    }
    if (_threadID != -1) {
        return iChangeThreadPriority(_threadID, _priority / 2) < 0 ? g_resultFailure : g_resultSuccess;
    }
    return g_resultSuccess;
}

igResult igPsx2Thread::activate()
{
    ThreadParam param;
    if (_function == 0) {
        return g_resultFailure;
    }
    if (isActive()) {
        return g_resultFailure;
    }
    _isDeferred = true;
    _stopRequested = false;
    memset(&param, 0, sizeof(param));
    param.entry = threadEntry;
    param.stack = _stack;
    param.stackSize = _stackSize;
    param.initPriority = _priority / 2;
    param.gpReg = _gp;
    igThreadManager::_ThreadManager->addThread(this);
    _threadID = CreateThread(&param);
    if (_threadID < 0) {
        _threadID = -1;
        return g_resultFailure;
    }
    if (_threadDoneSema->isActive()) {
        igResult deactivated = _threadDoneSema->deactivate();
    }
    igResult activated = _threadDoneSema->activate();
    _threadID = _StartThread(_threadID, this);
    if (_threadID == -1) {
        igThreadManager::_ThreadManager->removeThread(this);
        igResult closed = _threadDoneSema->deactivate();
        return g_resultFailure;
    }
    return g_resultSuccess;
}

bool igPsx2Thread::isActive() const
{
    int threadID = _threadID;
    bool active = false;
    if (threadID != -1) {
        int status = ReferThreadStatus(threadID, 0);
        if (status & 0xF) {
            active = true;
        }
    }
    return active;
}

igResult igPsx2Thread::deactivate()
{
    if (!_isMaster && isActive()) {
        return terminate();
    }
    return g_resultFailure;
}

igResult igPsx2Thread::getFunctionResult(bool block, void **result)
{
    if (!_threadDoneSema->isActive()) {
        return g_resultFailure;
    }
    igResult waited = _threadDoneSema->obtainResource(block);
    if (waited != g_resultFailure) {
        _threadDoneSema->releaseResource();
        *result = _result;
    }
    return waited;
}

igResult igPsx2Thread::setDeferred(int deferred)
{
    if (!_isMaster) {
        _isDeferred = (deferred == 1);
        return g_resultSuccess;
    }
    return g_resultFailure;
}

void igPsx2Thread::testStop()
{
    if (_stopRequested) {
        finish(0);
    }
}

void igPsx2Thread::enterStoppingPoint()
{
    if (_stopRequested) {
        finish(0);
    }
    _atStoppingPoint = true;
}

void igPsx2Thread::leaveStoppingPoint()
{
    _atStoppingPoint = false;
}

void igPsx2Thread::finish(void *result)
{
    _result = result;
    ((igPsx2ThreadManager *)igThreadManager::_ThreadManager)->finishThread(this);
}
}
}
