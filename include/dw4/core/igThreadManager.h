#ifndef DW4_CORE_IGTHREADMANAGER_H
#define DW4_CORE_IGTHREADMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* The threads there are, and which of them is running. 16 bytes. */
class igThreadManager : public igObject {
public:
    igNonRefCountedThreadList *_threadList;        /* +8 */
    igSemaphore *_sema;                            /* +12 */
    IG_ABSTRACT_OBJECT_DEFINE(igThreadManager)
    friend class igPsx2Thread;
    friend class igStandardQueue;
protected:
    static igMetaField *k_threadList;
public:
    static igMetaField *k_sema;
    static igThreadManager *_ThreadManager;
    static igThreadManager *getThreadManager() { return _ThreadManager; } /* our name */
    virtual igThread *getCallingThread() const = 0;
protected:
    virtual void addThread(igThread *thread) = 0;
public:
    virtual void removeThread(igThread *thread) = 0;
    static void userRegister();
    static void userUnregister();
private:
    static void arkRegisterUser();
public:
    static void _classDestructor();
};
}
}

#endif
