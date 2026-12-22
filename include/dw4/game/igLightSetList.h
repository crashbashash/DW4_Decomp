#ifndef DW4_GAME_IGLIGHTSETLIST_H
#define DW4_GAME_IGLIGHTSETLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igLightSet.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class igLightSetList : public Core::igTObjectList<igLightSet> {
public:
    IG_OBJECT_DEFINE(igLightSetList)
};
}
}

#endif
