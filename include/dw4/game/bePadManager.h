#ifndef DW4_GAME_BEPADMANAGER_H
#define DW4_GAME_BEPADMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beKeyboardReceiver.h"
#include "dw4/game/bePadDataList.h"
#include "dw4/game/beSystem.h"

namespace Gap {
namespace Bec {
/* Reads the controllers once a frame. Players, menus and scripts ask it. 32 bytes. */
class bePadManager : public igInfoManager {
public:
    igSmartPointer<beSystem> _system;              /* +16 */
    igSmartPointer<bePadDataList> _padList;        /* +20 */
    igSmartPointer<beKeyboardReceiver> _kbReceiver; /* +24 */
    bool _is1pAllDevice;                           /* +28 */
    bool _isPadDisable;                            /* +29 */
    char _pad30[2];
    IG_OBJECT_DEFINE(bePadManager)
    static igMetaField *k_system;
    static igMetaField *k_padList;
    static igMetaField *k_kbReceiver;
    static igMetaField *k_is1pAllDevice;
    static igMetaField *k_isPadDisable;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    bePadData *getPadForPlayer(int player);
};
}
}

#endif
