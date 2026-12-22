#ifndef DW4_CORE_IGMEMORYREFMETAFIELD_H
#define DW4_CORE_IGMEMORYREFMETAFIELD_H

#include "dw4/core/igRefMetaField.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A field that points to a block of memory whose elements have a known type. 80 bytes. */
class igMemoryRefMetaField : public igRefMetaField {
public:
    int _memSize;                                  /* +56 */
    igMetaField *_memType;                         /* +60 */
    bool _releaseOnCopy;                           /* +64 */
    bool _releaseOnReset;                          /* +65 */
    bool _refCounted;                              /* +66 */
    char _pad67[1];
    int _alignmentType;                            /* +68 */
    igSmartPointer<igMetaField> _memTypeRef;       /* +72 */
    igStringRef _poolName;                         /* +76 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igMemoryRefMetaField)
    IG_METAFIELD_SETUP(igMemoryRefMetaField)
private:
    static igMetaField *k_shallowCopyMethod;
    static igMetaField *k_memSize;
    static igMetaField *k_memType;
    static igMetaField *k_releaseOnCopy;
    static igMetaField *k_releaseOnReset;
    static igMetaField *k_resetMethod;
    static igMetaField *k_refCounted;
    static igMetaField *k_alignmentType;
    static igMetaField *k_memTypeRef;
protected:
    static igMetaField *k_poolName;
public:
    inline void setMemSize(int memSizeParam) { _memSize = memSizeParam; }
    inline int getMemSize() const { return _memSize; }
    inline void setReleaseOnCopy(bool releaseOnCopyParam) { _releaseOnCopy = releaseOnCopyParam; }
    inline bool getReleaseOnCopy() const { return _releaseOnCopy; }
    inline void setReleaseOnReset(bool releaseOnResetParam) { _releaseOnReset = releaseOnResetParam; }
    inline bool getReleaseOnReset() const { return _releaseOnReset; }
    inline void setRefCounted(bool refCountedParam) { _refCounted = refCountedParam; }
    inline bool getRefCounted() const { return _refCounted; }
    virtual unsigned short computeSize();
    void setPool(const char *poolName);
    const char *getPool();
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual void resetByValue(igObject *src);
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual void copyByValue(igObject *dst, const igObject *src);
    virtual void copyByValueShallow(igObject *dst, const igObject *src);
    virtual void print(const igObject *src, unsigned int deep, const char *indent);
    virtual void traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData);
    virtual int addToDirectory(igObject *obj, igDirectory *dir);
    virtual bool isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const;
    virtual bool isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const;
    void setDefault(igMemoryRef val);
    void setAlignmentType(const char *alignment);
private:
    void refObjects(igObject *obj);
    void releaseObjects(igObject *obj);
public:
    igResult allocateFieldMemory(igObject *object, unsigned int number, igMemoryPool *pool);
    inline void set(igObject *obj, igMemoryRef val) const { *(igRawRef *)((char *)obj + _offset) = val; }
    inline igMemoryRef get(const igObject *obj) const { return *(igMemoryRef *)((char *)obj + _offset); }
    inline igMemoryRef getDefault() { return *(igMemoryRef *)_default; }
};
}
}

#endif
