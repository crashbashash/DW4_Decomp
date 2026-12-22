#ifndef DW4_CORE_IGRAWREFARRAYMETAFIELD_H
#define DW4_CORE_IGRAWREFARRAYMETAFIELD_H

#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 60 bytes */
class igRawRefArrayMetaField : public igRawRefMetaField {
public:
    int _num;                                      /* +56 */
    IG_OBJECT_DEFINE(igRawRefArrayMetaField)
    IG_METAFIELD_SETUP(igRawRefArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
};
}
}

#endif
