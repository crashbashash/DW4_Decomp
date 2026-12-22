#ifndef DW4_CORE_IGSEMAPHORE_H
#define DW4_CORE_IGSEMAPHORE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 12 bytes */
class igSemaphore : public igNamedObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igSemaphore)
    virtual igResult activate() = 0;
    virtual igResult deactivate() = 0;
    virtual bool isActive() const = 0;
    virtual igResult setInitialResourceCount(unsigned int initCount) = 0;
    virtual unsigned int getInitialResourceCount() const = 0;
    virtual igResult setMaxResourceCount(unsigned int maxCount) = 0;
    virtual unsigned int getMaxResourceCount() const = 0;
    virtual unsigned int getCurrentResourceCount() const = 0;
    virtual igResult releaseResource() = 0;
    virtual igResult releaseResourceFromInterrupt() = 0; /* our name */
    virtual igResult obtainResource(bool block) = 0;
    virtual igResult obtainResourceFromInterrupt() = 0; /* our name */
    virtual igResult obtainResourcePseudoBlocking() = 0;
};
}
}

/* The mutually exclusive lock of alchemy-kit_202309 igCore/igSemaphore.h: constructed on the stack, it
 * obtains the semaphore (a null semaphore is no lock) and releases it with the scope. */
class igScopeLock {
public:
    igScopeLock(igSemaphore *semaphore) : _semaphore(semaphore) {
        if (_semaphore)
            _semaphore->obtainResource(true);
    }
    ~igScopeLock() {
        if (_semaphore)
            _semaphore->releaseResource();
    }
private:
    igSemaphore *_semaphore;
};

#endif
