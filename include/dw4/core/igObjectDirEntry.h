#ifndef DW4_CORE_IGOBJECTDIRENTRY_H
#define DW4_CORE_IGOBJECTDIRENTRY_H

#include "dw4/core/igDirEntry.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* The directory entry of an object: its class, by which it is made before its fields are read. 52 bytes. */
class igObjectDirEntry : public igDirEntry {
public:
    igSmartPointer<igMetaObject> _typeMeta;        /* +28 */
    igStringRef _typeMetaName;                     /* +32 */
    int _majorVersion;                             /* +36 */
    int _minorVersion;                             /* +40 */
    int _memoryPoolHandle;                         /* +44 */
    int _typeMetaIndex;                            /* +48 */
    IG_OBJECT_DEFINE(igObjectDirEntry)
    static igMetaField *k_typeMeta;
    static igMetaField *k_typeMetaName;
    static igMetaField *k_majorVersion;
    static igMetaField *k_minorVersion;
    static igMetaField *k_ref;
    static igMetaField *k_memoryPoolHandle;
private:
    static igMetaField *k_typeMetaIndex;
public:
    void setTypeMeta(igMetaObject *meta);
    virtual void releaseDefaults();
    virtual void setRef(void *refParam);
    virtual void refRef(void *refParam);
    virtual void releaseRef(void *refParam);
    virtual igDirEntry *share(igIGBFile *igb);
    virtual void refEntry(void *ref);
    virtual void releaseEntry(void *ref);
    virtual void setMemoryPoolHandle(int handle);
    virtual int getMemoryPoolHandle();
    virtual void readSetup(igIGBFile *igb);
    virtual void readReadVersion3(igIGBFile *igb);
    virtual void readRead(igIGBFile *igb);
    virtual void readFinishConstruction(bool doMakeConcrete);
    virtual void readPostRead(igIGBFile *igb);
    virtual void writeMakeProxy(igIGBFile *igb);
    virtual void writeComputeBufferSize(igIGBFile *igb);
    virtual void writeWrite(igIGBFile *igb);
};
}
}

#endif
