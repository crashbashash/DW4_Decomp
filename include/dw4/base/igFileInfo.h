#ifndef DW4_BASE_IGFILEINFO_H
#define DW4_BASE_IGFILEINFO_H

#include "dw4/core/igNamedObject.h"
#include "dw4/base/igFileInfoList.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igIGBFile.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Opt {
/* The infos of an .igb file, and of the files it refers to. 28 bytes. */
class igFileInfo : public igNamedObject {
public:
    igSmartPointer<igDirectory> _externalEntryList; /* +12 */
    igSmartPointer<igInfoList> _infoList;          /* +16 */
    igSmartPointer<igFileInfoList> _fileInfoList;  /* +20 */
    igSmartPointer<igIGBFile> _cachedFile;         /* +24 */
    IG_OBJECT_DEFINE(igFileInfo)
private:
    static igMetaField *k_externalEntryList;
public:
    static igMetaField *k_infoList;
    static igMetaField *k_fileInfoList;
    static igMetaField *k_cachedFile;
};
}
}

#endif
