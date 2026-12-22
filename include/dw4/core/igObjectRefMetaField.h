#ifndef DW4_CORE_IGOBJECTREFMETAFIELD_H
#define DW4_CORE_IGOBJECTREFMETAFIELD_H

#include "dw4/core/igRefMetaField.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 68 bytes */
class igObjectRefMetaField : public igRefMetaField {
public:
    igMetaObject *_metaObject;                     /* +56 */
    bool _refCounted;                              /* +60 */
    char _pad61[3];
    igStringRef _poolName;                         /* +64 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igObjectRefMetaField)
    IG_METAFIELD_SETUP(igObjectRefMetaField)
protected:
    static igMetaField *k_metaObject;
    static igMetaField *k_refCounted;
    static igMetaField *k_poolName;
public:
    inline void setRefCounted(bool refCountedParam) { _refCounted = refCountedParam; }
    inline bool getRefCounted() const { return _refCounted; }
    virtual unsigned short computeSize();
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual void decommission(igObject *src);
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual void resetByValue(igObject *src);
    virtual void resetByReference(igObject *src);
    virtual void copyByReference(igObject *dst, const igObject *src);
    virtual void copyByValue(igObject *dst, const igObject *src);
    virtual void copyByValueShallow(igObject *dst, const igObject *src);
    virtual int compare(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const;
    virtual void copyByReset(igObject *dst, const igObject *src);
    virtual void print(const igObject *src, unsigned int deep, const char *indent);
    virtual void traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData);
    virtual void releaseDefaults();
    virtual void initDefaults();
    void set(igObject *obj, igObject *val) const;
    virtual void setFromMemory(igObject *object, const void *fieldStorage);
    void setDefault(igObject *val);
    inline igObject *get(const igObject *obj) const { return *(igObject **)((char *)obj + _offset); }
};
}
}

#endif
