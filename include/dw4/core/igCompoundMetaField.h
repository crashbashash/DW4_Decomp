#ifndef DW4_CORE_IGCOMPOUNDMETAFIELD_H
#define DW4_CORE_IGCOMPOUNDMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igMetaFieldList.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A field that is a structure, with a metafield for each of its parts. 56 bytes. */
class igCompoundMetaField : public igMetaField {
public:
    igSmartPointer<igMetaFieldList> _fieldList;    /* +52 */
    IG_ABSTRACT_OBJECT_DEFINE(igCompoundMetaField)
    IG_METAFIELD_SETUP(igCompoundMetaField)
protected:
    static igMetaField *k_fieldList;
public:
    inline igMetaFieldList *getFieldList() const { return _fieldList; }
    virtual unsigned short computeSize();
    virtual void initDefaults();
    static void arkRegisterCompoundFields(igMetaFieldList *fieldList);
    virtual int computeTypeSize();
    virtual int computeRequiredAlignment();
    virtual void resetByValue(igObject *src);
    virtual void resetByReference(igObject *src);
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual void commission(igObject *src);
    virtual void decommission(igObject *src);
    virtual void copyByValue(igObject *dst, const igObject *src);
    virtual void copyByReference(igObject *dst, const igObject *src);
    virtual void copyByReset(igObject *dst, const igObject *src);
    virtual void copyByNoCopy(igObject *dst, const igObject *src);
    virtual void print(const igObject *src, unsigned int deep, const char *indent);
    virtual void traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData);
    virtual int addToDirectory(igObject *obj, igDirectory *dir);
    virtual int compare(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareNoCompare(const igObject *obj1, const igObject *obj2) const;
    virtual int getIoSize(const igObject *obj) const;
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual void endianSwapMemory(void *fieldMem, int nFieldElts) const;
    virtual void endianSwap(igObject *obj) const;
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
};
}
}

#endif
