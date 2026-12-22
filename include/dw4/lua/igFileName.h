#ifndef DW4_LUA_IGFILENAME_H
#define DW4_LUA_IGFILENAME_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
/* A file name that can be found in one of several folders. 16 bytes. */
class igFileName : public igNamedObject {
public:
    igSmartPointer<igNamedObjectList> _pathList;   /* +12 */
    IG_OBJECT_DEFINE(igFileName)
private:
    static igMetaField *k_pathList;
};
}

#endif
