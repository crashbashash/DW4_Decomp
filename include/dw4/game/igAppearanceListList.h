#ifndef DW4_GAME_IGAPPEARANCELISTLIST_H
#define DW4_GAME_IGAPPEARANCELISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAppearanceList.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class igAppearanceListList : public Core::igTObjectList<igAppearanceList> {
public:
    IG_OBJECT_DEFINE(igAppearanceListList)
};
}
}

#endif
