#ifndef DW4_GAME_NDMW_BENDMWTITLE2_H
#define DW4_GAME_NDMW_BENDMWTITLE2_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/ndmw/beNDMWMcUtilCtrl.h"

namespace Gap {
namespace Bec {
/* The title screen with its menu and options. 52 bytes. */
class beNDMWTitle2 : public beBaseInfoManager {
public:
    enum Message { RUN, GAMESTART };
    igSmartPointer<bePadManager> _padManager;      /* +32 */
    igSmartPointer<beNDMWMcUtilCtrl> _mcUtilCtrl;  /* +36 */
    bool _isMakeFileOK;                            /* +40 */
    char _pad41[3];
    int _select;                                   /* +44 */
    char _pad48[4];
    IG_OBJECT_DEFINE(beNDMWTitle2)
    static igMetaField *k_padManager;
    static igMetaField *k_mcUtilCtrl;
    static igMetaField *k_isMakeFileOK;
    static igMetaField *k_select;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

extern "C" {
extern bool g_commonSettingsValid;
}

#endif
