#ifndef DW4_CORE_IGPSX2THREAD_H
#define DW4_CORE_IGPSX2THREAD_H

#include "dw4/core/igThread.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* 64 bytes */
class igPsx2Thread : public igThread {
public:
    igSmartPointer<igSemaphore> _threadDoneSema;   /* +48 */
    void *_result;                                 /* +52 */
    bool _isDeferred;                              /* +56 */
    bool _stopRequested;                           /* +57 */
    bool _atStoppingPoint;                         /* +58 */
    char _pad59[1];
    int _threadID;                                 /* +60 */
    IG_OBJECT_DEFINE(igPsx2Thread)
private:
    static igMetaField *k_threadID;
    static igMetaField *k_threadDoneSema;
    static igMetaField *k_result;
    static igMetaField *k_isDeferred;
    static igMetaField *k_stopRequested;
    static igMetaField *k_atStoppingPoint;
public:
    friend class igPsx2ThreadManager;
    virtual void initDefaults();
    inline virtual void releaseDefaults() { if (!_userStack) { if (_stack != 0) { free(_stack); } } }
    virtual bool isEqual(igThread *thread) const;
    virtual igResult join(igThread *thread);
    virtual igResult internalSleep(unsigned long long nanoseconds);
    virtual void internalExitThread(void *returnValue);
    virtual igResult wakeup();
    virtual igResult wakeupFromInterrupt();
    virtual igResult waitForWakeup();
    virtual igResult activate();
    virtual igResult deactivate();
    virtual bool isActive() const;
    virtual igResult getFunctionResult(bool block, void **result);
    inline virtual unsigned int getRequiredStackAlignment() const { return 0x10; }
    inline virtual unsigned int getRequiredStackSizeDivisibility() const { return 0x10; }
    virtual igResult terminate();
    virtual igResult terminateFromInterrupt();
    virtual igResult suspend();
    virtual igResult suspendFromInterrupt();
    virtual igResult resume();
    virtual igResult resumeFromInterrupt();
    virtual igResult setPriority(Priority priority);
    virtual igResult setPriorityFromInterrupt(Priority priority);
    virtual void setThreadToCurrent();
    virtual igResult setDeferred(int deferred);
    virtual void testStop();
    void enterStoppingPoint();
    void leaveStoppingPoint();
private:
    void finish(void *result);
public:
    static void threadEntry(void *argument);
    int getThreadID() const { return _threadID; }
};
}
}

#endif
