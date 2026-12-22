#ifndef DW4_CORE_IGOBJECT_H
#define DW4_CORE_IGOBJECT_H

#include "dw4/support/gap_classes.h"
#include "dw4/core/igArkCore.h"

/* Declared here as in the kit (alchemy-kit_202309 igCore/igObject.h). The compiler writes the shared functions of the list
 * templates in reverse of the order in which it first sees the templates, and the original has them in the order this gives. */
namespace Gap {
namespace Core {
template <class T> class igTObjectList;
}
}

/* igObject::traverseFields' callback: (object, field or 0 for the object itself, the walk's data); a 1 for the object
 * ends the walk, a 1 for a field skips that field's elements. */
namespace Gap {
namespace Core {
typedef int (*igVisitMetaFieldFuncRef)(igObject *obj, igMetaField *mf, void *travData);
}
}

namespace Gap { namespace Core { class __internalFunctionList; } }
template <class T> struct igSmartPointer;
namespace Gap {
namespace Core {
/* The base of every reflected class: a reference count, the pool the object came from, and the functions that make,
 * copy, compare and save it. 8 bytes. */
class igObject {
protected:
    igObject();
    igObject(bool bootstrap);
    igObject(const igObject &other);
public:
    static void *operator new(unsigned int size, void *memory, void *unused) { return memory; }
    static void *operator new(unsigned int cSize, unsigned int allocSize, igMemoryPool *mp);
    static void *operator new(unsigned int cSize, unsigned int allocSize);
    static void operator delete(void *memory) { freeMemory(memory); }
    static void freeMemory(void *mem); /* our name */
    virtual void __bootstrapDestruct();
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual void userCopyDeep(const igObject *source);
    virtual void userCopyShallow(const igObject *source);
    virtual bool userIsAlikeDeep(const igObject *other) const;
    virtual bool userIsAlikeShallow(const igObject *other) const;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void initDefaults(); /* our name */
    virtual void releaseDefaults(); /* our name */
    virtual void userResetFields(bool resetPersistent);
    virtual void preWrite();
    virtual void preFileWrite();
    virtual void postRead();
    virtual void postFileRead();
    virtual void clean();
    virtual void makeAbstract(igMetaObject *meta);
    virtual void makeConcrete(igMetaObject *meta);
    enum CopyMethod { kShallowCopy, kDeepCopy, kConstructCopy };
    virtual igObject *createCopy(CopyMethod copyMethod) const;
    inline virtual igMetaObject *getMeta() const { return _Meta; }
protected:
    static igMetaObject *_Meta;
public:
    static void arkRegister();
    static __internalFunctionList *arkRegisterInternal();
    static inline igMetaObject *getClassMeta() { return _Meta; }
    static inline igMetaObject *getClassMetaSafe() { return _Meta; }
    static void *retrieveVTablePointer();
    static void arkRegisterInitialize();
    static __internalFunctionList *emptyArkRegisterInternal();
    static igMetaObject *emptyGetClassMetaSafe();
    friend class igMetaObject;
    friend class igIGBFile;
protected:
    void constructDerived(igMetaObject *meta);
    void constructDerivedFromFile(igMetaObject *meta);
public:
    void *getClassStorage() const;
private:
    void commission();
    void construct();
    void finishConstructDerivedFromFile(igMetaObject *typeMeta);
    void internalResetFields();
public:
    void destruct();
    void decommission();
    void traverseFields(igVisitMetaFieldFuncRef visitFunc, void *travData);
    void copyDeep(const igObject *source);
    void copyShallow(const igObject *source);
    bool isAlikeExactly(const igObject *other) const;
    bool isAlikeDeep(const igObject *other) const;
    bool isAlikeShallow(const igObject *other) const;
    int getIoSize() const;
    void printFields(unsigned int level, const char *indent);
    void *malloc(int size) const;
    void *mallocAligned(int size, unsigned short alignment) const;
    void *calloc(int count, int size) const;
    void *realloc(void *storage, int size) const;
    void *reallocAligned(void *storage, int size, unsigned short alignment) const;
    void free(void *storage) const;
    char *strdup(const char *string) const;
private:
    void internalRelease() const;
public:
    inline void release() const { _refAndMemPool._both--; if (_refAndMemPool._either._refCount == 0) internalRelease(); }
    static inline void release(igObject *obj) { if (obj != 0) obj->release(); }
    static inline void ref(const igObject *obj) { if (obj != 0) obj->ref(); }
    inline bool getScriptFlag() const { return _refAndMemPool._either._scriptFlag; }
    inline void setScriptFlag(bool val) { _refAndMemPool._either._scriptFlag = (int)val; }
    inline int getRefCount() const { return _refAndMemPool._either._refCount; }
    inline void ref() const { _refAndMemPool._both++; }
    int isOfType(const igMetaObject *meta) const;
    inline bool isNotOfType(const igMetaObject *meta) const { return !isOfType(meta); }
    void copy(const igObject *source, CopyMethod copyMethod);
    igSmartPointer<igObject> createCopyRef(CopyMethod copyMethod) const;
    igMemoryPool *getMemoryPool() const;
protected:
    union { mutable unsigned int _both; struct { mutable unsigned int _refCount : 23; mutable unsigned int _scriptFlag : 1; unsigned int _memPoolIndex : 8; } _either; } _refAndMemPool;
public:
    int readFromMemory(void *src, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap);
    int readFromMemoryVersion3(void *src, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap);
    int writeToMemory(void *dst, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap);
    void copyConstruct(const igObject *src); /* our name */
    void resetFields();
};
}
}

extern "C" {
/* igObject's constructor under its retail name. */
igObject *igObject_InitHeader(igObject *p);
void igObject_Destroy(igObject *object);

}

#endif
