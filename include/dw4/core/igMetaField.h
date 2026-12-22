#ifndef DW4_CORE_IGMETAFIELD_H
#define DW4_CORE_IGMETAFIELD_H

#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* The description of one field: its name, place and type, its default, and how it is reset, copied, compared and
 * saved. 52 bytes. */
class igMetaField : public igObject {
public:
    enum ResetType { kResetByValue, kResetByValueShallow, kResetByReference, kResetByNoReset };
    enum CopyType { kCopyByValue, kCopyByReference, kCopyByValueShallow, kCopyByReset, kCopyByNoCopy };
    enum IsAlikeCompareType { kIsAlikeCompareExactly, kIsAlikeCompareDeep, kIsAlikeCompareShallow, kIsAlikeCompareNoCompare };
    int _offset;                                   /* +8 */
    igStringRef _fieldName;                        /* +12 */
    short _typeIndex;                              /* +16 */
    short _internalIndex;                          /* +18 */
    unsigned short _size;                          /* +20 */
    char _pad22[2];
    igMetaObject *_parentMetaObject;               /* +24 */
    igMetaField **_externalEnumStorage;            /* +28 */
    igMemoryRef _default;                          /* +32 */
    char _resetMethod;                             /* +36 */
    bool _isRunTime;                               /* +37 */
    bool _persistent;                              /* +38 */
    char _shallowCopyMethod;                       /* +39 */
    char _deepCopyMethod;                          /* +40 */
    char _constructCopyMethod;                     /* +41 */
    char _isAlikeExactlyMethod;                    /* +42 */
    char _isAlikeDeepMethod;                       /* +43 */
    char _isAlikeShallowMethod;                    /* +44 */
    char _pad45[3];
    igFieldInvarianceFunction *_invarianceFunction; /* +48 */
    IG_BOOTSTRAP_ABSTRACT_OBJECT_DEFINE(igMetaField)
    static igMetaField *k_offset;
    static igMetaField *k_fieldName;
    static igMetaField *k_typeIndex;
    static igMetaField *k_internalIndex;
    static igMetaField *k_size;
    static igMetaField *k_parentMetaObject;
    static igMetaField *k_externalEnumStorage;
    static igMetaField *k_default;
    static igMetaField *k_resetMethod;
    static igMetaField *k_isRunTime;
    static igMetaField *k_persistent;
    static igMetaField *k_shallowCopyMethod;
    static igMetaField *k_deepCopyMethod;
    static igMetaField *k_constructCopyMethod;
    static igMetaField *k_isAlikeExactlyMethod;
    static igMetaField *k_isAlikeDeepMethod;
    static igMetaField *k_isAlikeShallowMethod;
private:
    static igMetaField *k_invarianceFunction;
protected:
    static igMetaField *_MetaField;
    void initDefaultMemory();
public:
    static inline igMetaField *getMetaField() { return _MetaField; }
    virtual igMetaField *getGenericMetaField() const;
    static inline void setMetaField(igMetaField *val) { _MetaField = val; }
    static __internalObjectList *getMetaFieldTypes();
    void setBasicProperties(const char *name, igMetaField **storage, int offset, igMetaObject *parent);
    void setFieldName(igStringRef name);
    inline const char *getFieldName() const { return _fieldName.p; }
    inline const void *getReadableMemory(const igObject *obj) const { return (const char *)obj + _offset; }
    inline void *getWritableMemory(igObject *obj) const { return (char *)obj + _offset; }
    inline const void *getDefaultMemory() const { return _default; }
    virtual void setFromMemory(igObject *obj, const void *fieldStorage);
    void setFromField(igObject *toObject, igMetaField *fromField, igObject *fromObject);
private:
    void copy(igObject *dst, const igObject *src, CopyType copyMethod);
public:
    /* The kit names the object `src` in reset and the functions behind it; it is the one that is written to. */
    void reset(igObject *src);
    void copyDeep(igObject *dst, const igObject *src);
    void copyShallow(igObject *dst, const igObject *src);
    igRawRef align(igRawRef rawPtr);
private:
    bool isAlike(const igObject *obj1, const igObject *obj2, int method) const;
public:
    bool isAlikeExactly(const igObject *obj1, const igObject *obj2) const;
    bool isAlikeDeep(const igObject *obj1, const igObject *obj2) const;
    bool isAlikeShallow(const igObject *obj1, const igObject *obj2) const;
    void validate();
    virtual unsigned short computeSize();
    virtual int computeTypeSize();
    virtual int computeRequiredAlignment();
    virtual void resetByValue(igObject *src);
    virtual void resetByNoReset(igObject *src);
    virtual void resetByReference(igObject *src);
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual void commission(igObject *src);
    virtual void decommission(igObject *src);
    virtual void setDefaultMemory(const void *mem);
    virtual void copyByValue(igObject *dst, const igObject *src);
    virtual void copyByReference(igObject *dst, const igObject *src);
    virtual void copyByValueShallow(igObject *dst, const igObject *src);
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
    int readFromMemoryVersion3(igObject *obj, const void *src, igDirectory *dir, bool endianSwap);
    int readFromMemory(igObject *obj, const void *src, igDirectory *dir, bool endianSwap);
    int writeToMemory(const igObject *obj, void *dst, igDirectory *dir, bool endianSwap);
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual void endianSwapMemory(void *fieldMem, int nFieldElts) const;
    virtual void endianSwap(igObject *obj) const;
    virtual int setByString(igObject *obj, const char *val, igDirectory *dir);
    virtual igStringRef getByString(const igObject *obj, igDirectory *dir);
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    virtual igStringRef convertMemoryToString(const void *mem, int num, igDirectory *dir, const char *hdr, int fieldIndent);
    virtual int convertStringToMemory(const char *val, void *mem, int num, igDirectory *dir);
    virtual void postRead();
    short getTypeIndex();
    inline unsigned short getSize() const { return _size; }
    virtual bool constructPerformsReset() const;
    char *getMangledName(igMemoryPool *pool) const; /* our name */
private:
    static igMetaEnum *ResetType_Meta;
public:
    static igMetaEnum *getResetTypeMetaEnum();
    void copyConstruct(igObject *dst, const igObject *src);
};
}
}

#endif
