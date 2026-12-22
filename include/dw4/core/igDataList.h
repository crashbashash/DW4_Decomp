#ifndef DW4_CORE_IGDATALIST_H
#define DW4_CORE_IGDATALIST_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* The base of all lists: equal elements in one block, which grows as needed. 20 bytes. */
class igDataList : public igObject {
public:
    int _count;                                    /* +8 */
    int _capacity;                                 /* +12 */
    unsigned char *_data;                          /* +16 */
    IG_OBJECT_DEFINE(igDataList)
protected:
    static igMetaField *k_count;
    static igMetaField *k_capacity;
    static igMetaField *k_data;
public:
    inline int getCount() const { return _count; }
    virtual int getElementSize() const;
    void resizeAndSetCount(int newCount, unsigned int itemSize);
    void setCapacity(int newCapacity, unsigned int itemSize);
protected:
    void insert(int pos, int numItems, const unsigned char *items, unsigned int itemSize);
    void append(int numitems, const unsigned char *items, unsigned int itemSize);
    void remove(int pos, unsigned int itemSize);
    int sortedFind(const unsigned char *item, igCompareFunction *compare, unsigned int itemSize) const;
    void resizeAndSetCount4For1(int value);
    void insert4(int pos, int numItems, const unsigned char *items);
    void append4(int numitems, const unsigned char *items);
    void remove4(int pos);
    int sortedFind4(const unsigned char *item, igCompareFunction *compare) const;
    int binaryInsert4(const unsigned char *item, igCompareFunction *compare) const;
};
}
}

#endif
