#ifndef DW4_CORE_IGSTANDARDQUEUE_H
#define DW4_CORE_IGSTANDARDQUEUE_H

#include "dw4/core/igQueue.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* A queue in a ring that grows to a limit. Taking from an empty one can wait. 44 bytes. */
class igStandardQueue : public igQueue {
public:
    igSmartPointer<igSemaphore> _insertLock;       /* +12 */
    igSmartPointer<igSemaphore> _removeLock;       /* +16 */
    igSmartPointer<igSemaphore> _queueSema;        /* +20 */
    unsigned int _capacity;                        /* +24 */
    unsigned int _insertElement;                   /* +28 */
    unsigned int _removeElement;                   /* +32 */
    void **_data;                                  /* +36 */
    unsigned int _maxCapacity;                     /* +40 */
    IG_OBJECT_DEFINE(igStandardQueue)
private:
    static igMetaField *k_insertLock;
    static igMetaField *k_removeLock;
    static igMetaField *k_queueSema;
    static igMetaField *k_capacity;
    static igMetaField *k_insertElement;
    static igMetaField *k_removeElement;
    static igMetaField *k_data;
    static igMetaField *k_maxCapacity;
public:
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void activate();
    virtual void deactivate();
    virtual bool isActive() const;
    virtual igResult insert(void *item, bool block);
    virtual igResult remove(void **item, bool block);
    virtual unsigned int getCount() const;
    virtual bool isFull() const;
    virtual igResult setCapacity(unsigned int capacity);
    virtual unsigned int getCapacity() const;
    virtual igResult setMaxCapacity(unsigned int maxCapacity);
    virtual unsigned int getMaxCapacity() const;
private:
    void resize(int capacity); /* our name */
};
}
}

#endif
