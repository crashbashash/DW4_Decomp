#ifndef DW4_GAME_NDMW_BENDMWMDLPLAYER_H
#define DW4_GAME_NDMW_BENDMWMDLPLAYER_H

#include "dw4/game/ndmw/beNDMWMdlPEBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The players' Digimon: reads the controller, fights, and opens the lists and the status screen. 56 bytes. */
class beNDMWMdlPlayer : public beNDMWMdlPEBase {
public:
    enum PanelCloseSeqList { SQ_SDMG, SQ_MDMG, SQ_LDMG, SQ_DDMG, SQ_DEAD, SQ_SLEP, SQ_STUN };
    igViewerSceneInfoManager *_viewerSIManager;    /* +44 */
    bePadManager *_padManager;                     /* +48 */
    beNDMWGameRam *_gameRam;                       /* +52 */
    IG_OBJECT_DEFINE(beNDMWMdlPlayer)
    static igMetaField *k_viewerSIManager;
    static igMetaField *k_padManager;
    static igMetaField *k_gameRam;
    virtual void begin();
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
    virtual void updateControl(beBaseInfoRam *ram);
    virtual void onWaitCheck(beBaseInfoRam *ram);
    virtual void onControlOff(beBaseInfoRam *ram);
    virtual void onFreeze(beBaseInfoRam *ram);
    virtual void onRemove(beBaseInfoRam *ram);
    virtual void onErase(beBaseInfoRam *ram);
    virtual void onSequenceChange(beBaseInfoRam *ram);
    static igMetaEnum *getPanelCloseSeqListMetaEnum();
private:
    static igMetaEnum *PanelCloseSeqList_Meta;
};
}
}

#endif
