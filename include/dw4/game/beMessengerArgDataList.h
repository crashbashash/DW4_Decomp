#ifndef DW4_GAME_BEMESSENGERARGDATALIST_H
#define DW4_GAME_BEMESSENGERARGDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMessengerArgData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMessengerArgDataList : public Core::igTObjectList<beMessengerArgData> {
public:
    IG_OBJECT_DEFINE(beMessengerArgDataList)
};
}
}

#endif
