#ifndef DW4_GAME_BETIMER_H
#define DW4_GAME_BETIMER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beTimerDataList.h"

namespace Gap {
namespace Bec {
/* Runs a script when a time is up. The time can start over whenever somebody touches a controller. 40 bytes. */
class beTimer : public igInfoManager {
public:
    beSystem *_system;                             /* +16 */
    bePadManager *_padManager;                     /* +20 */
    beLua *_luaManager;                            /* +24 */
    igSmartPointer<beTimerDataList> _dataList;     /* +28 */
    long long _oldWorldTime;                       /* +32 */
    IG_OBJECT_DEFINE(beTimer)
    static igMetaField *k_system;
    static igMetaField *k_padManager;
    static igMetaField *k_luaManager;
    static igMetaField *k_dataList;
    static igMetaField *k_oldWorldTime;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    bool hasPadInput();
};
}
}

#endif
