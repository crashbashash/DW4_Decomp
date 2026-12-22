#ifndef DW4_GAME_BELUADATAOBJECTIST_H
#define DW4_GAME_BELUADATAOBJECTIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beLuaDataObject.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beLuaDataObjectist : public Core::igTObjectList<beLuaDataObject> {
public:
    IG_OBJECT_DEFINE(beLuaDataObjectist)
};
}
}

#endif
