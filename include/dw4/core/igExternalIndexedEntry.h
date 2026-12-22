#ifndef DW4_CORE_IGEXTERNALINDEXEDENTRY_H
#define DW4_CORE_IGEXTERNALINDEXEDENTRY_H

#include "dw4/core/igDirEntry.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* A reference to something in another directory, by the numbers of the directory and of its entry. 52 bytes. */
class igExternalIndexedEntry : public igDirEntry {
public:
    int _directoryIndex;                           /* +28 */
    int _entryIndex;                               /* +32 */
    igSmartPointer<igMetaObject> _entryType;       /* +36 */
    int _entryTypeIndex;                           /* +40 */
    igSmartPointer<igMetaObject> _objectType;      /* +44 */
    int _objectTypeIndex;                          /* +48 */
    IG_OBJECT_DEFINE(igExternalIndexedEntry)
private:
    static igMetaField *k_directoryIndex;
public:
    static igMetaField *k_entryIndex;
    static igMetaField *k_entryType;
    static igMetaField *k_entryTypeIndex;
    static igMetaField *k_objectType;
    static igMetaField *k_objectTypeIndex;
    inline void setDirectoryIndex(int directoryIndexParam) { _directoryIndex = directoryIndexParam; }
    inline int getDirectoryIndex() const { return _directoryIndex; }
    inline void setEntryIndex(int entryIndexParam) { _entryIndex = entryIndexParam; }
    inline int getEntryIndex() const { return _entryIndex; }
    virtual void readPreRead(igIGBFile *igb);
};
}
}

#endif
