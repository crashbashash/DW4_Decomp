#ifndef DW4_GAME_BEMESSENGERGROUP_H
#define DW4_GAME_BEMESSENGERGROUP_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/game/beBaseInfoRamList.h"

namespace Gap {
namespace Bec {
/* Everybody who listens to one group of messages, such as PLAYER or SOUND. 24 bytes. */
class beMessengerGroup : public igNamedObject {
public:
    igSmartPointer<igStringRefList> _infoNameList; /* +12 */
    igSmartPointer<igIntList> _ramNoList;          /* +16 */
    igSmartPointer<beBaseInfoRamList> _ramList;    /* +20 */
    IG_OBJECT_DEFINE(beMessengerGroup)
private:
    static igMetaField *k_infoNameList;
public:
    static igMetaField *k_ramNoList;
    static igMetaField *k_ramList;
};
}
}

#endif
