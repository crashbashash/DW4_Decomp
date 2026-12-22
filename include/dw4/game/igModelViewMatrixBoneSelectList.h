#ifndef DW4_GAME_IGMODELVIEWMATRIXBONESELECTLIST_H
#define DW4_GAME_IGMODELVIEWMATRIXBONESELECTLIST_H
#include "dw4/scenegraph/igModelViewMatrixBoneSelect.h"

namespace Gap {
namespace Bec {

/* The game library's own list class, registered beside the scene graph's of the same name. */
class igModelViewMatrixBoneSelectList : public Gap::Core::igTObjectList<igModelViewMatrixBoneSelect> {
public:
    IG_OBJECT_DEFINE(igModelViewMatrixBoneSelectList)
};
}
}

#endif
