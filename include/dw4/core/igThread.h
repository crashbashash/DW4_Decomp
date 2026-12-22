#ifndef DW4_CORE_IGTHREAD_H
#define DW4_CORE_IGTHREAD_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igObjectMacros.h"

/* What a thread runs (igCore/igThread.h): it is handed the thread's argument, and its result becomes the thread's. */
typedef void *igThreadFunction(void *argument);

namespace Gap {
namespace Core {
/* 48 bytes */
class igThread : public igNamedObject {
public:
    enum Priority { kFirst = 0, kLow = 0x32, kNormal = 0x80, kHigh = 0xC8, kUrgent = 0xFF, kLast = 0xFF };
    enum State { kJoinable, kUnJoinable };
    enum Scope { kLocal, kGlobal, kGlobalBound };
    enum Type { kUser, kSystem };
    Type _type;                                    /* +12 */
    Scope _scope;                                  /* +16 */
    State _state;                                  /* +20 */
    Priority _priority;                            /* +24 */
    void *_arg;                                    /* +28 */
    void *_stack;                                  /* +32 */
    unsigned int _stackSize;                       /* +36 */
    igThreadFunction *_function;                   /* +40 */
    bool _isMaster;                                /* +44 */
    bool _userStack;                               /* +45 */
    char _pad46[2];
    IG_ABSTRACT_OBJECT_DEFINE(igThread)
    static igMetaEnum *getPriorityMetaEnum();
    static igMetaEnum *getStateMetaEnum();
    static igMetaEnum *getScopeMetaEnum();
    static igMetaEnum *getTypeMetaEnum();
private:
    static igMetaEnum *Priority_Meta;
public:
    static igMetaEnum *State_Meta;
    static igMetaEnum *Scope_Meta;
    static igMetaEnum *Type_Meta;
protected:
    static igMetaField *k_priority;
    static igMetaField *k_type;
    static igMetaField *k_scope;
    static igMetaField *k_state;
    static igMetaField *k_arg;
    static igMetaField *k_stack;
    static igMetaField *k_stackSize;
    static igMetaField *k_function;
    static igMetaField *k_isMaster;
    static igMetaField *k_userStack;
public:
    /* The original's linker left it out: igPsx2Thread's is the only one that calls it, and has it in place. */
    inline virtual void initDefaults() { _stack = mallocAligned(_stackSize, getRequiredStackAlignment()); }
    virtual bool isEqual(igThread *thread) const = 0;
    virtual igResult join(igThread *thread) = 0;
    virtual igResult internalSleep(unsigned long long nanoseconds) = 0;
    virtual void internalExitThread(void *returnValue) = 0;
    virtual igResult wakeup() = 0; /* our name */
    virtual igResult wakeupFromInterrupt() = 0; /* our name */
    virtual igResult waitForWakeup() = 0; /* our name */
    virtual igResult activate() = 0;
    virtual igResult deactivate() = 0;
    virtual bool isActive() const = 0;
    inline virtual igResult setFunction(igThreadFunction *function) {
        if (!isActive()) {
            _function = function;
            return g_resultSuccess;
        }
        return g_resultFailure;
    }
    inline virtual igThreadFunction *getFunction() const { return _function; }
    inline virtual igResult setFunctionArgument(void *argument) {
        if (!isActive()) {
            _arg = argument;
            return g_resultSuccess;
        }
        return g_resultFailure;
    }
    inline virtual void *getFunctionArgument() const { return _arg; }
    inline virtual igResult setStack(void *stack, unsigned int stackSize) {
        if (!isActive()) {
            if ((unsigned int)stack & 0xF) {
                return g_resultFailure;
            }
            if (!_userStack) {
                if (_stack != 0) {
                    free(_stack);
                }
            }
            _stack = stack;
            _userStack = true;
            _stackSize = stackSize;
            return g_resultSuccess;
        }
        return g_resultFailure;
    }
    inline virtual void *getStack() const { return _stack; }
    inline virtual igResult createStack(unsigned int stackSize) {
        if (!isActive()) {
            if (stackSize & 0xF) {
                return g_resultFailure;
            }
            _stackSize = stackSize;
            if (!_userStack) {
                if (_stack != 0) {
                    free(_stack);
                }
            }
            _userStack = false;
            _stack = mallocAligned(_stackSize, getRequiredStackAlignment());
            return g_resultSuccess;
        }
        return g_resultFailure;
    }
    inline virtual unsigned int getStackSize() const { return _stackSize; }
    virtual igResult getFunctionResult(bool block, void **result) = 0;
    virtual unsigned int getRequiredStackAlignment() const = 0;
    virtual unsigned int getRequiredStackSizeDivisibility() const = 0;
    virtual igResult terminate() = 0; /* our name */
    virtual igResult terminateFromInterrupt() = 0; /* our name */
    virtual igResult suspend() = 0; /* our name */
    virtual igResult suspendFromInterrupt() = 0; /* our name */
    virtual igResult resume() = 0; /* our name */
    virtual igResult resumeFromInterrupt() = 0; /* our name */
    virtual igResult setPriority(Priority priority);
    virtual igResult setPriorityFromInterrupt(Priority priority) = 0; /* our name */
    inline virtual igResult setType(Type type) { return g_resultFailure; } /* our name */
    inline virtual igResult setScope(Scope scope) { return g_resultFailure; } /* our name */
    inline virtual igResult setState(State state) { return g_resultFailure; } /* our name */
    virtual void setThreadToCurrent() = 0;
    virtual igResult setDeferred(int deferred) = 0; /* our name */
    virtual void testStop() = 0; /* our name */
};
}
}

#endif
