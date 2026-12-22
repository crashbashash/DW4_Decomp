#ifndef DW4_SCENEGRAPH_IGANIMATIONTRANSITIONDEFINITIONLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONTRANSITIONDEFINITIONLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationTransitionDefinition.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationTransitionDefinitionList : public Core::igTObjectList<igAnimationTransitionDefinition> {
public:
    IG_OBJECT_DEFINE(igAnimationTransitionDefinitionList)
};
}
}

#endif
