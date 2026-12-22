#ifndef DW4_GAME_BESTATICINFOCTL_H
#define DW4_GAME_BESTATICINFOCTL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoList.h"

namespace Gap {
namespace Bec {
/* Collects the things of a stage that have no manager of their own, for whoever asks. 36 bytes. */
class beStaticInfoCtl : public beBaseInfoManager {
public:
    enum Message { GETINFOLIST };
    igSmartPointer<beBaseInfoList> _staticInfoList; /* +32 */
    IG_OBJECT_DEFINE(beStaticInfoCtl)
    static igMetaField *k_staticInfoList;
    virtual void end();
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

#endif
