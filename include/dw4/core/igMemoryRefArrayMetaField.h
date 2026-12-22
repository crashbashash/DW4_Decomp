#ifndef DW4_CORE_IGMEMORYREFARRAYMETAFIELD_H
#define DW4_CORE_IGMEMORYREFARRAYMETAFIELD_H

#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 84 bytes */
class igMemoryRefArrayMetaField : public igMemoryRefMetaField {
public:
    int _num;                                      /* +80 */
    IG_OBJECT_DEFINE(igMemoryRefArrayMetaField)
    IG_METAFIELD_SETUP(igMemoryRefArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    inline igMemoryRef get(const igObject *obj, int index) const { return ((igMemoryRef *)((char *)obj + _offset))[index]; }
    void setDefault(unsigned int index, igMemoryRef val);
    virtual void traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData);
};
}
}

#endif
