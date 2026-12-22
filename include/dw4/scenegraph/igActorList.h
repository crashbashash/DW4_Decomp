#ifndef DW4_SCENEGRAPH_IGACTORLIST_H
#define DW4_SCENEGRAPH_IGACTORLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igActor.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igActorList : public Core::igTObjectList<igActor> {
public:
    IG_OBJECT_DEFINE(igActorList)
};
}
}

#endif
