#ifndef DW4_SCENEGRAPH_IGMODELVIEWMATRIXBONESELECTLIST_H
#define DW4_SCENEGRAPH_IGMODELVIEWMATRIXBONESELECTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igModelViewMatrixBoneSelect.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igModelViewMatrixBoneSelectList : public Core::igTObjectList<igModelViewMatrixBoneSelect> {
public:
    IG_OBJECT_DEFINE(igModelViewMatrixBoneSelectList)
};
}
}

#endif
