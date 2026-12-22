#ifndef DW4_CORE_IGOBJECTREFARRAYMETAFIELD_H
#define DW4_CORE_IGOBJECTREFARRAYMETAFIELD_H

#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 72 bytes */
class igObjectRefArrayMetaField : public igObjectRefMetaField {
public:
    int _num;                                      /* +68 */
    IG_OBJECT_DEFINE(igObjectRefArrayMetaField)
    IG_METAFIELD_SETUP(igObjectRefArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual void decommission(igObject *src);
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    virtual void resetByValue(igObject *src);
    virtual void resetByReference(igObject *src);
    virtual void copyByReference(igObject *dst, const igObject *src);
    virtual void copyByValue(igObject *dst, const igObject *src);
    virtual void copyByValueShallow(igObject *dst, const igObject *src);
    virtual void copyByReset(igObject *dst, const igObject *src);
    virtual bool isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const;
    void set(igObject *obj, int index, igObject *val) const;
    inline igObject *get(const igObject *obj, int index) const { return ((igObject **)((char *)obj + _offset))[index]; }
    void setDefault(unsigned int index, igObject *val);
    virtual void traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData);
};
}
}

#endif
