#ifndef DW4_GAME_BEBASEINFOMANAGER_H
#define DW4_GAME_BEBASEINFOMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoList.h"

namespace Gap {
namespace Bec {
/* The base of the game's managers. Each takes the things of its class from the loaded files, updates their copies
 * once a frame and answers messages for them. 32 bytes. */
class beBaseInfoManager : public igInfoManager {
public:
    beSystem *_system;                             /* +16 */
    beMessenger *_messenger;                       /* +20 */
    igSmartPointer<beBaseInfoList> _infoList;      /* +24 */
    bool _isUpdateRun;                             /* +28 */
    char _pad29[3];
    IG_ABSTRACT_OBJECT_DEFINE(beBaseInfoManager)
    static igMetaField *k_system;
    static igMetaField *k_messenger;
    static igMetaField *k_infoList;
    static igMetaField *k_isUpdateRun;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    virtual void onAddInfo(beBaseInfo *info);
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta() = 0;
    virtual void updateRam(beBaseInfoRam *ram) = 0;
    virtual void prepare() = 0;
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
};
}
}

#endif
