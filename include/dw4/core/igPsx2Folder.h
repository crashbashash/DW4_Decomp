#ifndef DW4_CORE_IGPSX2FOLDER_H
#define DW4_CORE_IGPSX2FOLDER_H

#include "dw4/core/igFolder.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* 12 bytes */
class igPsx2Folder : public igFolder {
public:
    IG_OBJECT_DEFINE(igPsx2Folder)
    virtual igSmartPointer<igStringRefList> getFiles() const;
    virtual igSmartPointer<igStringRefList> getSubFolders() const;
    virtual igSmartPointer<igStringRefList> getFilesAndSubFolders() const;
    static void trimPath(igStringObj *path);
};
}
}

#endif
