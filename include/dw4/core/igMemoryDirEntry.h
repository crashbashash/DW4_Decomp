#ifndef DW4_CORE_IGMEMORYDIRENTRY_H
#define DW4_CORE_IGMEMORYDIRENTRY_H

#include "dw4/core/igDirEntry.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* The directory entry of a block of memory: its size, the type of its elements and its alignment. 56 bytes. */
class igMemoryDirEntry : public igDirEntry {
public:
    int _memSize;                                  /* +28 */
    int _memTypeSize;                              /* +32 */
    igMetaField *_memType;                         /* +36 */
    int _memTypeIndex;                             /* +40 */
    int _alignmentTypeIndex;                       /* +44 */
    int _memoryPoolHandle;                         /* +48 */
    bool _refCounted;                              /* +52 */
    char _pad53[3];
    IG_OBJECT_DEFINE(igMemoryDirEntry)
    static igMetaField *k_memSize;
    static igMetaField *k_memTypeSize;
    static igMetaField *k_memType;
    static igMetaField *k_memTypeIndex;
    static igMetaField *k_alignmentTypeIndex;
    static igMetaField *k_memoryPoolHandle;
private:
    static igMetaField *k_refCounted;
public:
    void setMemType(igMetaField *type);
    inline igMetaField *getMemType() { return _memType; }
    virtual igDirEntry *share(igIGBFile *igb);
    virtual void setMemoryPoolHandle(int handle);
    virtual int getMemoryPoolHandle();
    virtual void readSetup(igIGBFile *igb);
    virtual void readReadVersion3(igIGBFile *igb);
    virtual void readRead(igIGBFile *igb);
    virtual void readMemorySpecial(igIGBFile *igb);
    virtual void readFinishConstruction(bool doMakeConcrete);
    virtual void writeComputeBufferSize(igIGBFile *igb);
    virtual void writeMemorySpecial(igIGBFile *igb);
    virtual int refNeedsEntryForPostFileReadCleanup();
};
}
}

#endif
