#ifndef DW4_GFX_IGVERTEXDATALIST_H
#define DW4_GFX_IGVERTEXDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igVertexData.h"

namespace Gap {
namespace Gfx {
/* 20 bytes */
class igVertexDataList : public Core::igTObjectList<igVertexData> {
public:
    IG_OBJECT_DEFINE(igVertexDataList)
    // The first vertex data of the list holding component `type` number `index`, or 0.
    igVertexData *findVertexData(igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int index = 0);
    // The same, with `userID` as well.
    igVertexData *findVertexDataByUserID(igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int userID, unsigned int index = 0);
};
}
}

#endif
