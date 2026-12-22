#ifndef DW4_IGOBJECTMACROS_H
#define DW4_IGOBJECTMACROS_H

#include "dw4/core/igMemoryPoolType.h"

/* The reflection members every registered class declares, as Alchemy's object macros spell them
 * (alchemy-kit_202309 include/igCore/igObjectMacros.h: IG_OBJECT_COMMON, IG_OBJECT_DEFINE,
 * IG_ABSTRACT_OBJECT_DEFINE, IG_OBJECT_BOOTSTRAP, IG_OBJECT_BOOTSTRAP_NON_ABSTRACT, IG_BOOTSTRAP_OBJECT_DEFINE,
 * IG_BOOTSTRAP_ABSTRACT_OBJECT_DEFINE), kept to the members
 * this engine's registration has: _Meta is the handle
 * the registrar fills, arkRegisterInternal registers the class (a subclass passes it as its parent
 * registrar), arkRegister runs that once, getClassTypeSafe registers on first use and returns _Meta,
 * getClassTypeLazy creates the bare metaobject, _instantiateFromPool registers the class and creates an
 * instance from a pool, getClassMetaSafe is the class's own accessor and
 * getClassMeta the one a subclass passes for its parent, arkRegisterInitialize adds the fields,
 * arkRegisterMetaValidate creates and validates a metafield type's own descriptor instance, and
 * retrieveVTablePointer reads the vtable of a class that can be instantiated. Their definitions are the
 * library's generated boilerplate. getMeta is the kit's inline accessor: in a class derived from the
 * polymorphic Gap::Core::igObject it overrides that root's virtual slot 20, so the compiler writes it
 * with the class's vtable; in a flat struct it is a plain accessor and adds no vtable. _instantiateRef names the class
 * for a smart pointer to create a new object of it (`igSmartPointer<igInfoList> list = igInfoList::_instantiateRef()`),
 * _instantiateRefFromPool the pool as well,
 * and dynamicCast is the object when it is of the class, else null. */
#ifdef __cplusplus
struct igMetaObject;
struct igMetaField;
struct CallbackArray;

template <class T> class igTypeWrapper {};
template <class T> struct igTypeWrapperWithMemoryPool {
    igMemoryPoolView *_memoryPool;
    igTypeWrapperWithMemoryPool(igMemoryPoolView *mp) : _memoryPool(mp) {}
};

#define IG_OBJECT_COMMON(CLASSNAME) \
    typedef CLASSNAME ThisClass; \
    protected: \
    static igMetaObject *_Meta; \
    private: \
    static void arkRegisterInitialize(); \
    static void arkRegisterMetaValidate(); \
    public: \
    static CLASSNAME *_instantiateFromPool(igMemoryPoolView *pool); \
    static inline CLASSNAME *_instantiate() { return _instantiateFromPool(0); } \
    static inline igTypeWrapper<CLASSNAME> _instantiateRef() { return igTypeWrapper<CLASSNAME>(); } \
    static inline igTypeWrapperWithMemoryPool<CLASSNAME> _instantiateRefFromPool(igMemoryPoolView *mp) { return igTypeWrapperWithMemoryPool<CLASSNAME>(mp); } \
    static void arkRegister(); \
    static CallbackArray *arkRegisterInternal(); \
    static inline igMetaObject *getClassMeta() { return _Meta; } \
    static inline igMetaObject *getClassMetaSafe() { return getClassTypeSafe(); } \
    static igMetaObject *getClassTypeSafe(); \
    static igMetaObject *getClassTypeLazy(); \
    static inline CLASSNAME *dynamicCast(Gap::Core::igObject *object) \
    { \
        if (object && object->isOfType(CLASSNAME::getClassMeta())) \
            return (CLASSNAME *)object; \
        return 0; \
    } \
    inline igMetaObject *getMeta() const { return _Meta; }

#define IG_OBJECT_NON_ABSTRACT(CLASSNAME) \
    public: \
    static void *retrieveVTablePointer();

#define IG_OBJECT_DEFINE(CLASSNAME) \
    IG_OBJECT_NON_ABSTRACT(CLASSNAME) \
    IG_OBJECT_COMMON(CLASSNAME)

#define IG_ABSTRACT_OBJECT_DEFINE(CLASSNAME) \
    IG_OBJECT_COMMON(CLASSNAME)

/* A bootstrap class (igMetaField, igMetaObject, ...) is constructed before the object system runs: it
 * declares its constructors and the slot-0 destruct override itself. */
#define IG_OBJECT_BOOTSTRAP(CLASSNAME) \
    public: \
    CLASSNAME(); \
    CLASSNAME(bool boot); \
    CLASSNAME(const CLASSNAME &other); \
    virtual void __bootstrapDestruct();

/* A bootstrap class that can be instantiated also overrides the root's copy slot (the kit's createCopy). */
#define IG_OBJECT_BOOTSTRAP_NON_ABSTRACT(CLASSNAME) \
    public: \
    virtual Gap::Core::igObject *cloneViaMetadata(int copyMode);

#define IG_BOOTSTRAP_OBJECT_DEFINE(CLASSNAME) \
    IG_OBJECT_NON_ABSTRACT(CLASSNAME) \
    IG_OBJECT_BOOTSTRAP_NON_ABSTRACT(CLASSNAME) \
    IG_OBJECT_BOOTSTRAP(CLASSNAME) \
    IG_OBJECT_COMMON(CLASSNAME)

#define IG_BOOTSTRAP_ABSTRACT_OBJECT_DEFINE(CLASSNAME) \
    IG_OBJECT_BOOTSTRAP(CLASSNAME) \
    IG_OBJECT_COMMON(CLASSNAME)

/* Every metafield type keeps one instance describing a field of its type (alchemy-kit_202309
 * include/igCore/igMetaField.h, IG_METAFIELD_SETUP): getMetaField registers the class on first use and
 * returns it, and the inline getGenericMetaField overrides igMetaField's slot with it. */
#define IG_METAFIELD_SETUP(METAFIELDTYPE) \
    protected: \
    static METAFIELDTYPE *_MetaField; \
    public: \
    static METAFIELDTYPE *getMetaField(); \
    inline virtual Gap::Core::igMetaField *getGenericMetaField() const { return _MetaField; } \
    static void setMetaField(METAFIELDTYPE *val) { _MetaField = val; }
#endif

#endif
