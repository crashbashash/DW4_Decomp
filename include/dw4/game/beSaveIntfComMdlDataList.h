#ifndef DW4_GAME_BESAVEINTFCOMMDLDATALIST_H
#define DW4_GAME_BESAVEINTFCOMMDLDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beSaveIntfComMdlData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beSaveIntfComMdlDataList : public Core::igTObjectList<beSaveIntfComMdlData> {
public:
    IG_OBJECT_DEFINE(beSaveIntfComMdlDataList)
};
}
}

#endif
