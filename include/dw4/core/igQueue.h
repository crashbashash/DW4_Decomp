#ifndef DW4_CORE_IGQUEUE_H
#define DW4_CORE_IGQUEUE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igThreadList.h"

namespace Gap {
namespace Core {
/* Pointers handed from one thread to another, and the threads that take them out. 12 bytes. */
class igQueue : public igObject {
public:
    igSmartPointer<igThreadList> _serviceThreads;  /* +8 */
    IG_ABSTRACT_OBJECT_DEFINE(igQueue)
private:
    static igMetaField *k_serviceThreads;
public:
    typedef igResult igQueueFunction(void *argument);
    virtual void releaseDefaults();
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual bool isActive() const = 0;
    virtual igResult insert(void *item, bool block) = 0;
    virtual igResult remove(void **item, bool block) = 0;
    virtual unsigned int getCount() const = 0;
    virtual bool isFull() const = 0;
    virtual igResult setCapacity(unsigned int capacity) = 0;
    virtual unsigned int getCapacity() const = 0;
    virtual igResult setMaxCapacity(unsigned int maxCapacity) = 0;
    virtual unsigned int getMaxCapacity() const = 0;
    igThread *addServiceFunction(igQueueFunction *service, unsigned int stackSize);
    void removeAllServiceFunctions();
};
}
}

#endif
