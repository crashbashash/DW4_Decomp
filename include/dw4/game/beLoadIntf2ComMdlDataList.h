#ifndef DW4_GAME_BELOADINTF2COMMDLDATALIST_H
#define DW4_GAME_BELOADINTF2COMMDLDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beLoadIntf2ComMdlData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beLoadIntf2ComMdlDataList : public Core::igTObjectList<beLoadIntf2ComMdlData> {
public:
    IG_OBJECT_DEFINE(beLoadIntf2ComMdlDataList)
};
}
}

#endif
