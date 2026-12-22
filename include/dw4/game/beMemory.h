#ifndef DW4_GAME_BEMEMORY_H
#define DW4_GAME_BEMEMORY_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Does nothing in this version. 36 bytes. */
class beMemory : public igInfoManager {
public:
    beMessenger *_messenger;                       /* +16 */
    bePadManager *_padManager;                     /* +20 */
    bool _isDisp;                                  /* +24 */
    char _pad25[3];
    int _colorIndex;                               /* +28 */
    int _updateCount;                              /* +32 */
    IG_OBJECT_DEFINE(beMemory)
    static igMetaField *k_messenger;
    static igMetaField *k_padManager;
    static igMetaField *k_isDisp;
    static igMetaField *k_colorIndex;
    static igMetaField *k_updateCount;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
};
}
}

#endif
