#ifndef DW4_CORE_IGPSX2SEMAPHORE_H
#define DW4_CORE_IGPSX2SEMAPHORE_H

#include "dw4/core/igSemaphore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Core {
/* 24 bytes */
class igPsx2Semaphore : public igSemaphore {
public:
    int _semaID;                                   /* +12 */
    unsigned int _initCount;                       /* +16 */
    unsigned int _maxCount;                        /* +20 */
    IG_OBJECT_DEFINE(igPsx2Semaphore)
private:
    static igMetaField *k_semaID;
    static igMetaField *k_initCount;
    static igMetaField *k_maxCount;
public:
    virtual igResult activate();
    virtual igResult deactivate();
    inline virtual bool isActive() const { return _semaID != -1; }
    virtual igResult setInitialResourceCount(unsigned int initCount);
    virtual unsigned int getInitialResourceCount() const;
    virtual igResult setMaxResourceCount(unsigned int maxCount);
    virtual unsigned int getMaxResourceCount() const;
    virtual unsigned int getCurrentResourceCount() const;
    virtual igResult releaseResource();
    virtual igResult releaseResourceFromInterrupt();
    virtual igResult obtainResource(bool block);
    virtual igResult obtainResourceFromInterrupt();
    virtual igResult obtainResourcePseudoBlocking();
    inline virtual void releaseDefaults() { if (isActive()) { deactivate(); } igSemaphore::releaseDefaults(); }
};
}
}

#endif
