#ifndef DW4_GAME_BETEXTURECTRL_H
#define DW4_GAME_BETEXTURECTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beTextureCtrlWork.h"

namespace Gap {
namespace Bec {
/* Puts the textures of one file on the models of another when a stage begins. 40 bytes. */
class beTextureCtrl : public beBaseInfoManager {
public:
    bool _isFirstTime;                             /* +32 */
    char _pad33[3];
    igSmartPointer<beTextureCtrlWork> _work;       /* +36 */
    IG_OBJECT_DEFINE(beTextureCtrl)
    static igMetaField *k_isFirstTime;
    static igMetaField *k_work;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
};
}
}

#endif
