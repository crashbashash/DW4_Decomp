#ifndef DW4_CORE_IGEXTERNALINFOENTRY_H
#define DW4_CORE_IGEXTERNALINFOENTRY_H

#include "dw4/core/igDirEntry.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A reference that an info of another directory resolves: the info's name, and the key to ask it for. 40 bytes. */
class igExternalInfoEntry : public igDirEntry {
public:
    igStringRef _key;                              /* +28 */
    int _directoryIndex;                           /* +32 */
    igStringRef _infoName;                         /* +36 */
    IG_OBJECT_DEFINE(igExternalInfoEntry)
private:
    static igMetaField *k_key;
public:
    static igMetaField *k_directoryIndex;
    static igMetaField *k_infoName;
    inline const char *getKey() const { return _key.p; }
    inline void setDirectoryIndex(int directoryIndexParam) { _directoryIndex = directoryIndexParam; }
    inline int getDirectoryIndex() const { return _directoryIndex; }
    inline const char *getInfoName() const { return _infoName.p; }
    inline void setKey(const char *keyParam) { _key = keyParam; }
    inline void setInfoName(const char *infoNameParam) { _infoName = infoNameParam; }
    virtual void readSetup(igIGBFile *igb);
};
}
}

#endif
