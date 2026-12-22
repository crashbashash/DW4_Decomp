#ifndef DW4_CORE_IGSTRINGARRAYMETAFIELD_H
#define DW4_CORE_IGSTRINGARRAYMETAFIELD_H

#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 64 bytes */
class igStringArrayMetaField : public igStringMetaField {
public:
    int _num;                                      /* +60 */
    IG_OBJECT_DEFINE(igStringArrayMetaField)
    IG_METAFIELD_SETUP(igStringArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    void setDefault(unsigned int index, igStringRef val);
    virtual void destruct(igObject *src);
};
}
}

#endif
