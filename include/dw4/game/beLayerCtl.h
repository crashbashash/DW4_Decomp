#ifndef DW4_GAME_BELAYERCTL_H
#define DW4_GAME_BELAYERCTL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* Sorts a stage's scene into named layers, which scripts show and hide. 40 bytes. */
class beLayerCtl : public beBaseInfoManager {
public:
    enum SwtCtl { CLR, SET, DISPOFF = 0, DISPON, FLIP };
    enum Message { ORDER, SWITCH, REMOVE, GETNAMELIST, GETLAYERNODE, INFO };
    bool _isOrdered;                               /* +32 */
    char _pad33[3];
    igSmartPointer<igSwitch> _layerSwt;            /* +36 */
    IG_OBJECT_DEFINE(beLayerCtl)
    static igMetaField *k_isOrdered;
    static igMetaField *k_layerSwt;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    static igMetaEnum *getSwtCtlMetaEnum();
private:
    static igMetaEnum *SwtCtl_Meta;
public:
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
