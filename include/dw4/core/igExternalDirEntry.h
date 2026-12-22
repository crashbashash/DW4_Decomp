#ifndef DW4_CORE_IGEXTERNALDIRENTRY_H
#define DW4_CORE_IGEXTERNALDIRENTRY_H

#include "dw4/core/igDirEntry.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A reference to something in another file, by the file's name and the name of the entry there. 44 bytes. */
class igExternalDirEntry : public igDirEntry {
public:
    igStringRef _directoryName;                    /* +28 */
    igStringRef _entryName;                        /* +32 */
    int _entryIndex;                               /* +36 */
    igStringRef _externalFilePath;                 /* +40 */
    IG_OBJECT_DEFINE(igExternalDirEntry)
private:
    static igMetaField *k_ref;
public:
    static igMetaField *k_directoryName;
    static igMetaField *k_entryName;
    static igMetaField *k_entryIndex;
protected:
    static igMetaField *k_externalFilePath;
public:
    void setDirectoryName(const char *dirName);
    inline const char *getDirectoryName() const { return _directoryName.p; }
    inline const char *getEntryName() const { return _entryName.p; }
    virtual bool resolve(igResolveFunction *userFunction);
    virtual bool load(igResolveFunction *userFunction);
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void setRef(void *refParam);
    virtual void readSetup(igIGBFile *igb);
};
}
}

#endif
