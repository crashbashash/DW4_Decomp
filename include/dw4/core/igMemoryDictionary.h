#ifndef DW4_CORE_IGMEMORYDICTIONARY_H
#define DW4_CORE_IGMEMORYDICTIONARY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedIntListNoClean.h"

namespace Gap {
namespace Core {
/* Which pool a block of memory came from, by its address, in a hash table. 24 bytes. */
class igMemoryDictionary : public igObject {
public:
    int _capacity;                                 /* +8 */
    int _count;                                    /* +12 */
    igSmartPointer<igUnsignedIntListNoClean> _memoryEntries; /* +16 */
    int _cachedIndex;                              /* +20 */
    IG_OBJECT_DEFINE(igMemoryDictionary)
protected:
    static igMetaField *k_capacity;
public:
    static igMetaField *k_count;
    static igMetaField *k_memoryEntries;
    static igMetaField *k_cachedIndex;
    virtual int getCapacity();
    virtual void setCapacity(int capacity);
    virtual void activate();
    virtual void deactivate();
    virtual void reset();
    virtual bool isActive() const;
    virtual int getCount() const;
    virtual igResult find(const void *address, int &poolIndex);
    virtual igResult add(const void *address, int poolIndex);
    virtual igResult remove(const void *address);
protected:
    virtual int hash(const void *address) const;
public:
    virtual igResult rehash(int size);
};
}
}

#endif
