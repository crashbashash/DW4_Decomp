#ifndef DW4_CORE_IGMETAOBJECT_H
#define DW4_CORE_IGMETAOBJECT_H

#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* The description of a class: its name, size, parent and fields. It makes the objects of the class. 100 bytes. */
class igMetaObject : public igObject {
public:
    enum Validity { kInheritance = 1, kFields = 2, kInternals = 4, kBusy = 8 };
    int _id;                                       /* +8 */
    int _index;                                    /* +12 */
    int _majorVersion;                             /* +16 */
    int _minorVersion;                             /* +20 */
    bool _volatile;                                /* +24 */
    bool _persistent;                              /* +25 */
    bool _abstractState;                           /* +26 */
    char _pad27[1];
    igStringRef _name;                             /* +28 */
    int _runTimeSize;                              /* +32 */
    int _validity;                                 /* +36 */
    __internalObjectList *_metaFields;             /* +40 */
    int _instanceCount;                            /* +44 */
    __internalNonRefCountedObjectList *_instances; /* +48 */
    __internalNonRefCountedObjectList *_children;  /* +52 */
    igMetaObject *_parent;                         /* +56 */
    igGetMetaObjectFunction *_abstractProxy;       /* +60 */
    igGetMetaObjectFunction *_writeProxy;          /* +64 */
    igObject *_templateObject;                     /* +68 */
    int _sizeofSize;                               /* +72 */
    igClassSetupFunction *_setupFunction;          /* +76 */
    igClassCleanupFunction *_cleanupFunction;      /* +80 */
    igGetMetaObjectFunction *_getMetaObjectFunction; /* +84 */
    unsigned short _requiredAlignment;             /* +88 */
    char _pad90[2];
    void *_vTablePointer;                          /* +92 */
    igStringRef _poolName;                         /* +96 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igMetaObject)
    static igMetaField *k_id;
    static igMetaField *k_index;
    static igMetaField *k_majorVersion;
    static igMetaField *k_minorVersion;
    static igMetaField *k_volatile;
    static igMetaField *k_persistent;
    static igMetaField *k_abstractState;
    static igMetaField *k_name;
    static igMetaField *k_runTimeSize;
    static igMetaField *k_validity;
    static igMetaField *k_metaFields;
    static igMetaField *k_instanceCount;
    static igMetaField *k_instances;
    static igMetaField *k_children;
    static igMetaField *k_parent;
    static igMetaField *k_abstractProxy;
    static igMetaField *k_writeProxy;
    static igMetaField *k_templateObject;
    static igMetaField *k_sizeofSize;
    static igMetaField *k_setupFunction;
    static igMetaField *k_cleanupFunction;
    static igMetaField *k_getMetaObjectFunction;
    static igMetaField *k_requiredAlignment;
    static igMetaField *k_vTablePointer;
    static igMetaField *k_poolName;
    inline void setMajorVersion(int majorVersion) { _majorVersion = majorVersion; }
    inline int getMajorVersion() const { return _majorVersion; }
    inline void setMinorVersion(int minorVersion) { _minorVersion = minorVersion; }
    inline int getMinorVersion() const { return _minorVersion; }
    inline void setPersistent(bool persistent) { _persistent = persistent; }
    inline bool getPersistent() const { return _persistent; }
    inline void setAbstractState(bool abstractState) { _abstractState = abstractState; }
    inline bool getAbstractState() const { return _abstractState; }
    inline int getRunTimeSize() const { return _runTimeSize; }
    inline int getInstanceCount() const { return _instanceCount; }
    inline void setAbstractProxy(igGetMetaObjectFunction *abstractProxy) { _abstractProxy = abstractProxy; }
    inline igGetMetaObjectFunction * getAbstractProxy() const { return _abstractProxy; }
    inline void setWriteProxy(igGetMetaObjectFunction *writeProxy) { _writeProxy = writeProxy; }
    inline igGetMetaObjectFunction * getWriteProxy() const { return _writeProxy; }
    inline void setSetupFunction(igClassSetupFunction *setupFunction) { _setupFunction = setupFunction; }
    inline void setCleanupFunction(igClassCleanupFunction *cleanupFunction) { _cleanupFunction = cleanupFunction; }
    inline void setVTablePointer(void *vTablePointer) { _vTablePointer = vTablePointer; }
    inline const void *getVTablePointer() const { return _vTablePointer; }
    static igMetaObject *findType(const char *name);
    static void registerClassDestructor(void (*f)());
    static void registerClassRegistrationCallback(void (*f)(igMetaObject *));
    static int appendUniqueMetaObjectToListWithParents(igMetaObjectList *moList, igMetaObject *mo);
    void appendToArkCore();
    inline void setup() { if (_setupFunction != 0) (*_setupFunction)(this); }
    igObject *createPersistentInstance(igMemoryPool *mp) const;
    igObject *createInstance() const;
    igSmartPointer<igObject> createInstanceRef() const;
    igObject *createInstance(igMemoryPool *mp) const;
    igSmartPointer<igObject> createInstanceRef(igMemoryPool *mp) const;
    int getInstanceCount(bool includeDerived) const;
    inline void setInheritanceInitialized() { _validity |= kInheritance; }
    inline bool isInheritanceInitialized() const { return (_validity & kInheritance) ? true : false; }
    inline void setInitialized() { _validity |= kFields; }
    inline bool isInitialized() const { return (_validity & kFields) ? true : false; }
    void validate();
    inline void setValid() { _validity |= kInternals; }
    inline void setInvalid() { _validity &= ~kInternals; }
    inline bool isValid() const { return (_validity & kInternals) ? true : false; }
    inline void setBusy() { _validity |= kBusy; }
    inline void setUnbusy() { _validity &= ~kBusy; }
    inline bool isBusy() const { return (_validity & kBusy) ? true : false; }
    void appendMetaField(igMetaField *meta);
    void validateAndAppendMetaField(igMetaField *meta);
    void validateAndSetMetaField(int index, igMetaField *meta);
    void instantiateAndAppendFields(FieldFactory *instFuncs, int count);
    void setMetaFieldBasicPropertiesAndValidateAll(const char **names, igMetaField ***enumStorage, int *offsets, int start);
    igMetaField *getMetaField(igMetaField *which) const;
    igMetaField *getIndexedMetaField(int index) const;
    igMetaField *getMetaField(const char *fieldName) const;
    int getMetaFieldCount() const;
    int getChildCount() const;
    igMetaObject *getChild(int index) const;
    int getDerivedTypeCount() const;
    igMetaObject *getDerivedType(int index) const;
    int isOfType(const igMetaObject *meta) const;
    inline bool isNotOfType(const igMetaObject *meta) const { return !(isOfType(meta) != 0); }
    inline igMetaObject *getParent() const { return _parent; }
    inline void setGetMetaObjectFunction(igGetMetaObjectFunction *func) { _getMetaObjectFunction = func; }
    void setName(const char *name);
    inline const char *getName() const { return _name.p; }
    inline int getIndex() const { return _index; }
    inline __internalObjectList *getMetaFields() const { return _metaFields; }
    inline __internalNonRefCountedObjectList *getChildren() const { return _children; }
    inline void setSizeofSize(int size) { _sizeofSize = size; }
    inline int getSizeofSize() const { return _sizeofSize; }
    inline igObject *getTemplateObject() const { return _templateObject; }
    inline int getAllocSize() const { return _runTimeSize + _sizeofSize; }
    void appendRunTimeField(igMetaField *mf);
    void appendRunTimeFieldAndValidate(igMetaField *mf);
    void validateWithChildren();
    void initParentInfo(igMetaObject *parent);
    int getRegularFieldCount();
    inline unsigned short getRequiredAlignment() const { return _requiredAlignment; }
    igResult moveVTable(igMemoryPool *pool);
    const char *getPool();
};
}
}

namespace Gap {
namespace Core {

/* Runs a class's arkRegisterInternal and then the functions it leaves. */
void igArkRegister(__internalFunctionList *(*registerFunc)());

/* Registers a class: its parent first, then its metaobject with name, size, vtable and fields. Returns the functions to run
 * once the whole chain of registrations is through, ending with `defFuncs` and, the first time, `userFunc`. */
__internalFunctionList *igArkRegister(bool abstract, igMetaObject **metaObjectPtr,
    __internalFunctionList *(*parentRegisterFunc)(), igMetaObject *(*parentMetaFunc)(), igMetaObject *(*metaFunc)(),
    const char *name, int size, void *(*vtable)(), void (*initializeFunc)(), void (*userFunc)(), igDeferredFunctionPtr *defFuncs);

}
using Core::igArkRegister;
}
using Gap::Core::igArkRegister;

#endif
