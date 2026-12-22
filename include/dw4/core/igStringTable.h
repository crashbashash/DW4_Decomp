#ifndef DW4_CORE_IGSTRINGTABLE_H
#define DW4_CORE_IGSTRINGTABLE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCharListNoClean.h"
#include "dw4/core/igIntListNoClean.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* Strings, each kept once and known by its place; a hash table finds it again. 24 bytes. */
class igStringTable : public igObject {
public:
    int _capacity;                                 /* +8 */
    int _hashCapacity;                             /* +12 */
    igSmartPointer<igCharListNoClean> _strings;    /* +16 */
    igSmartPointer<igIntListNoClean> _hashIndex;   /* +20 */
    IG_OBJECT_DEFINE(igStringTable)
protected:
    static igMetaField *k_capacity;
public:
    static igMetaField *k_hashCapacity;
    static igMetaField *k_strings;
    static igMetaField *k_hashIndex;
    void setCapacity(int capacity);
    void setHashCapacity(int capacity);
    void activate();
    void deactivate();
    void reset();
    int getCount() const;
    igResult setCount(int count);
    const char *get(int offset) const;
    int append(const char *string);
    int appendUnique(const char *string);
    int find(const char *string) const;
    int next(int offset) const;
protected:
    virtual int hash(const char *string) const;
public:
    virtual bool addHashString(const char *string, int stringOffset);
    virtual void rehash(int size);
};
}
}

#endif
