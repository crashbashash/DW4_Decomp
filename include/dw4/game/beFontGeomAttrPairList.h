#ifndef DW4_GAME_BEFONTGEOMATTRPAIRLIST_H
#define DW4_GAME_BEFONTGEOMATTRPAIRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beFontGeomAttrPair.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beFontGeomAttrPairList : public Core::igTObjectList<beFontGeomAttrPair> {
public:
    IG_OBJECT_DEFINE(beFontGeomAttrPairList)
};
}
}

#endif
