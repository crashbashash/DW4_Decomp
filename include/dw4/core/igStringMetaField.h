#ifndef DW4_CORE_IGSTRINGMETAFIELD_H
#define DW4_CORE_IGSTRINGMETAFIELD_H

#include "dw4/core/igRefMetaField.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 60 bytes */
class igStringMetaField : public igRefMetaField {
public:
    bool _refCounted;                              /* +56 */
    char _pad57[3];
    IG_BOOTSTRAP_OBJECT_DEFINE(igStringMetaField)
    IG_METAFIELD_SETUP(igStringMetaField)
private:
    static igMetaField *k_shallowCopyMethod;
    static igMetaField *k_destruct;
    static igMetaField *k_refCounted;
public:
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    virtual int getIoSize(const igObject *obj) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    virtual void resetByValue(igObject *src);
    virtual void copyByValue(igObject *dst, const igObject *src);
    virtual void copyByValueShallow(igObject *dst, const igObject *src);
    virtual int compare(const igObject *obj1, const igObject *obj2) const;
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual bool isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const;
    virtual void endianSwap(igObject *obj) const;
    virtual void endianSwapMemory(void *mem, int nElts) const;
    virtual void releaseDefaults();
    virtual void initDefaults();
    inline void set(igObject *obj, igStringRef val) const { *(igStringRef *)((char *)obj + _offset) = val; }
    virtual void setFromMemory(igObject *object, const void *fieldStorage);
    void setDefault(const char *def);
    inline const char *getDefault() const { return *(const char **)_default; }
    inline const igStringRef &get(const igObject *obj) const { return *(const igStringRef *)((char *)obj + _offset); }
};
}
}

/* igStringMetaField: the metafield class's metaobject and descriptor calls. */

extern "C" {

int igStrcasecmp(const char *s1, const char *s2);

}

#endif
