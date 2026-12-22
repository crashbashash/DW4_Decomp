#ifndef DW4_CORE_IGDIRENTRY_H
#define DW4_CORE_IGDIRENTRY_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* One reference that a directory holds, to an object or to memory, and how it is read from a file and written to it.
 * 28 bytes. */
class igDirEntry : public igNamedObject {
public:
    enum ResolveMethod { kLocal, kNameSpace, kGlobal };
    enum RefType { kObjectRef, kMemoryRef, kRawRef };
    int _index;                                    /* +12 */
    ResolveMethod _resolveMethod;                  /* +16 */
    RefType _refType;                              /* +20 */
    void *_ref;                                    /* +24 */
    IG_OBJECT_DEFINE(igDirEntry)
    static igMetaEnum *getResolveMethodMetaEnum();
private:
    static igMetaEnum *ResolveMethod_Meta;
public:
    static igMetaEnum *getRefTypeMetaEnum();
private:
    static igMetaEnum *RefType_Meta;
public:
    static igMetaField *k_index;
    static igMetaField *k_resolveMethod;
    static igMetaField *k_refType;
    static igMetaField *k_ref;
    inline void *getRef() const { return _ref; }
    virtual void initDefaults();
    virtual void setRef(void *refParam);
    virtual void refRef(void *refParam);
    virtual void releaseRef(void *refParam);
    virtual igDirEntry *share(igIGBFile *igb);
    virtual void refEntry(void *ref);
    virtual void releaseEntry(void *ref);
    virtual void setMemoryPoolHandle(int handle);
    virtual int getMemoryPoolHandle();
    virtual void readSetup(igIGBFile *igb);
    virtual void readPreRead(igIGBFile *igb);
    virtual void readReadVersion3(igIGBFile *igb);
    virtual void readRead(igIGBFile *igb);
    virtual void readMemorySpecial(igIGBFile *igb);
    virtual void readFinishConstruction(bool doMakeConcrete);
    virtual void readPostRead(igIGBFile *igb);
    virtual void writeMakeProxy(igIGBFile *igb);
    virtual void writeComputeBufferSize(igIGBFile *igb);
    virtual void writeWrite(igIGBFile *igb);
    virtual void writeMemorySpecial(igIGBFile *igb);
    virtual int refNeedsEntryForPostFileReadCleanup();
};
}
}

#endif
