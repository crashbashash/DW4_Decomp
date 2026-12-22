#ifndef DW4_CORE_IGCALLSTACKTABLE_H
#define DW4_CORE_IGCALLSTACKTABLE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igIntListNoClean.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedIntListNoClean.h"

namespace Gap {
namespace Core {
/* Call stacks, each kept once and known by its number; a hash table finds it again. 24 bytes. */
class igCallStackTable : public igObject {
public:
    int _capacity;                                 /* +8 */
    int _hashCapacity;                             /* +12 */
    igSmartPointer<igUnsignedIntListNoClean> _callStacks; /* +16 */
    igSmartPointer<igIntListNoClean> _hashIndex;   /* +20 */
    IG_OBJECT_DEFINE(igCallStackTable)
protected:
    static igMetaField *k_capacity;
public:
    static igMetaField *k_hashCapacity;
    static igMetaField *k_callStacks;
    static igMetaField *k_hashIndex;
    void setCapacity(int capacity);
    void setHashCapacity(int capacity);
    void activate();
    void deactivate();
    void reset();
    virtual int getCount() const;
    virtual igResult setCount(int count);
    virtual igCallStack get(int offset) const;
    virtual int append(igCallStack callStack);
    virtual int appendUnique(igCallStack callStack);
    virtual int find(igCallStack callStack) const;
protected:
    virtual int hash(igCallStack callStack) const;
public:
    virtual bool addHashCallStack(igCallStack callStack, int callStackOffset);
    virtual void rehash(int size);
};
}
}

#endif
