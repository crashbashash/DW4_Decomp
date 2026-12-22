/* reflected.h first, outside the guard: reflected.h includes this header back once the Gap root
 * Gap::Core::igObject is complete, and a smart-pointer member of a converted class then finds the template. */
#include "dw4/support/reflected.h"
#ifndef DW4_IGSMARTPOINTER_H
#define DW4_IGSMARTPOINTER_H
#include "dw4/core/igObject.h"

/* igObject with its vtable as a real vptr, for classes whose virtual functions are called. It carries
 * the kit's ref and release, forwarding to igObject's. */
class igVirtualObject {
public:
    virtual void firstSlot();
    unsigned int _refCount;
    inline void ref() const { ((const igObject *)this)->ref(); }
    inline void release() const { ((const igObject *)this)->release(); }
    /* matching construct: release takes the pointer by reference to const — the second load of the first temporary's
     * pointer in igVisualContext::setVertexArray */
    static inline void release(const igVirtualObject *const &obj) { if (obj != 0) ((const igObject *)obj)->release(); }
    static inline void ref(igVirtualObject *obj) { if (obj != 0) ((const igObject *)obj)->ref(); }
};

static inline void igObject_Destroy(igVirtualObject *object) { igObject_Destroy((igObject *)object); }

enum RetainReference { kRetainReference };

/* The pointer word an object list copies in on insert, holding the reference the list takes. It is
 * a class member, not a plain pointer local: Gap::Core::igDirectory::addObjectRef and igIGBFile::writeShareEntries store the word and load
 * it back from its stack slot before the null test (`sw v0,104(sp); lw v1,104(sp); beqz v1`), which
 * MWCC emits for a member read after the constructor's store. A scalar local or parameter is tested
 * from the register and stored in the branch delay slot (712 bytes against retail's 716, and 720
 * against 724). */
template <class T> struct RetainedWord {
    T *p;
    RetainedWord(T *object) : p(object) { T::ref(p); }
};

/* A pointer word handed to a list insert as a temporary argument, which the insert helper retains
 * after it is stored: retail stores the word, then loads the list into the null test's delay slot
 * (`sw v0,124(sp); lw v1,124(sp); beqz v1; lw a0,16(s1)`). RetainedWord, which retains in its
 * constructor, leaves that slot empty (+4 B per insert). */
struct HeldWord {
    igObject *p;
    HeldWord(igObject *object) : p(object) {}
    void retain() const { igObject::ref(p); }
};

/* The kit's smart pointer (alchemy-kit_202309 igCore/igSmartPointer.h): every count change is the kit's
 * static igObject::ref/release, which the kit calls as `igObject::ref((igObject *)_ptr)`. DW4 calls it
 * through the held class, `T::ref(p)`: a class inherits the root's statics, and igVirtualObject
 * carries forwarders to them. The
 * pointer then reaches the static uncast, which is what retail's codegen needs: an explicit cast makes MWCC
 * copy the argument, and the release of a temporary no longer reloads p from its stack slot (below); and
 * the call binds at instantiation, so the template reads no class the Gap section declares later.
 * DW4's pointer adopts the reference a T * hands it (retain with kRetainReference), and its assignments are
 * the kit's igSmartPointerAssign written inline (ref the new object, release the old, store), as retail
 * inlines them; `clear()` releases directly, as deep as retail's units without `-inline level=8` inline.
 * A temporary smart pointer (one built in an argument bound to a const reference, or a by-value
 * return used in place) is released with p reloaded from its stack slot after the count store. A
 * named local passed the same way is released from one read. So a caller that shows the reload
 * holds a temporary, not a second class. */
template <class T> struct igSmartPointer {
    T *p;
    igSmartPointer() : p(0) {}
    igSmartPointer(T *object) : p(object) {}
    igSmartPointer(T *object, RetainReference) : p(object) { T::ref(p); }
    igSmartPointer(const igSmartPointer &other) : p(other.p) { retain(); }
    template <class U> igSmartPointer(const igSmartPointer<U> &other) : p((T *)other.p) { retain(); }
    /* a new object of the class U::_instantiateRef() names */
    template <class U> igSmartPointer(const igTypeWrapper<U> &) : p(U::_instantiate()) {}
    /* and one in the pool U::_instantiateRefFromPool() is given */
    template <class U> igSmartPointer(const igTypeWrapperWithMemoryPool<U> &wrapper) : p(U::_instantiateFromPool(wrapper._memoryPool)) {}
    ~igSmartPointer() { T::release(p); }
    T *get() const { return p; }
    T *operator->() const { return p; }
    operator T *() const { return p; }
    void retain() const { T::ref(p); }
    void release() { T::release(p); }
    void clear() {
        T::release(p);
        p = 0;
    }
    template <class U> igSmartPointer &operator=(const igTypeWrapper<U> &) {
        T::release(p);
        p = U::_instantiate();
        return *this;
    }
    template <class U> igSmartPointer &operator=(const igTypeWrapperWithMemoryPool<U> &wrapper) {
        T::release(p);
        p = U::_instantiateFromPool(wrapper._memoryPool);
        return *this;
    }
    igSmartPointer &operator=(T *next) {
        T::ref(next);
        T::release(p);
        p = next;
        return *this;
    }
    igSmartPointer &operator=(const igSmartPointer &other) {
        T *next = other.p;
        T::ref(next);
        T::release(p);
        p = next;
        return *this;
    }
    template <class U> igSmartPointer &operator=(const igSmartPointer<U> &other) {
        T *next = (T *)other.p;
        T::ref(next);
        T::release(p);
        p = next;
        return *this;
    }
};

struct igStringRef;

/* The out-of-line igSmartPointer<T> destructors no unit's object holds as the compiler's
 * copy: each releases the held object, then frees the pointer itself when the delete flag is positive.
 * Every T has the same body; T only names the symbol. */
extern "C" {
igSmartPointer<igObject> *igSmartPointer_beDataBase_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igCharMetricsList_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igGroup_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igIntListList_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igLightingStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igMatrix44fList_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igModelViewMatrixBoneSelect_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igSceneInfo_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igLightStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igLightSet_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igCamera_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
}

#endif
