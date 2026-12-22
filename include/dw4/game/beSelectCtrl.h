#ifndef DW4_GAME_BESELECTCTRL_H
#define DW4_GAME_BESELECTCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Lets a player choose from a row of answers with a cursor, for questions and menus. 40 bytes. */
class beSelectCtrl : public beBaseInfoManager {
public:
    enum MsgAction { GENERATE, ISEND, GETSELECT, ISSELECTNOW, FO2TOP, ISFO2TOP, REMOVE };
    bePadManager *_padManager;                     /* +32 */
    bool _isEnableCtrl;                            /* +36 */
    char _pad37[3];
    IG_OBJECT_DEFINE(beSelectCtrl)
    static igMetaField *k_padManager;
    static igMetaField *k_isEnableCtrl;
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
