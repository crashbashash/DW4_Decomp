#ifndef DW4_CORE_IGFOLDER_H
#define DW4_CORE_IGFOLDER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Core {
/* A folder of the file system, to list what is in it. 12 bytes. */
class igFolder : public igObject {
public:
    igStringRef _folderName;                       /* +8 */
    IG_OBJECT_DEFINE(igFolder)
protected:
    static igMetaField *k_folderName;
public:
    inline void setFolderName(const char *folderNameParam) { _folderName = folderNameParam; }
    inline const char *getFolderName() const { return _folderName.p; }
    void appendRelativePath(const char *subdir);
    virtual igStringObjRef getPathToFile(const char *fileName) const;
    virtual igSmartPointer<igStringRefList> getFiles() const { return 0; }
    virtual igSmartPointer<igStringRefList> getSubFolders() const { return 0; }
    virtual igSmartPointer<igStringRefList> getFilesAndSubFolders() const { return 0; }
};
}
}

#endif
