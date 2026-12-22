#ifndef DW4_GAME_BEWEAPON_H
#define DW4_GAME_BEWEAPON_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beWeaponAttachDataList.h"

namespace Gap {
namespace Bec {
/* Puts the weapon a player holds into the hands of the Digimon. 36 bytes. */
class beWeapon : public beBaseInfoManager {
public:
    enum MsgAction { GENERATE, REMOVE, GETINFONAME };
    igSmartPointer<beWeaponAttachDataList> _attachDataList; /* +32 */
    IG_OBJECT_DEFINE(beWeapon)
    static igMetaField *k_attachDataList;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
