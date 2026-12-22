#ifndef DW4_GAME_LIBNDMWRUNTIMEPLUGIN_H
#define DW4_GAME_LIBNDMWRUNTIMEPLUGIN_H

#include "dw4/insight/igInsightPlugin.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWAfsSetup.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLogo.h"
#include "dw4/game/ndmw/beNDMWMdlEBullet.h"
#include "dw4/game/ndmw/beNDMWMdlEffect.h"
#include "dw4/game/ndmw/beNDMWMdlEnemy.h"
#include "dw4/game/ndmw/beNDMWMdlItem.h"
#include "dw4/game/ndmw/beNDMWMdlMapBase.h"
#include "dw4/game/ndmw/beNDMWMdlMapCursor.h"
#include "dw4/game/ndmw/beNDMWMdlObject.h"
#include "dw4/game/ndmw/beNDMWMdlPBullet.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer2.h"
#include "dw4/game/ndmw/beNDMWPanelWaza.h"
#include "dw4/game/ndmw/beNDMWSaveCtrl.h"
#include "dw4/game/ndmw/beNDMWSaveIntf.h"
#include "dw4/game/ndmw/beNDMWStageCtl.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"

namespace Gap {
namespace Bec {
/* Creates the managers only this game has and gives them to the engine. 92 bytes. */
class libNdmwRuntimePlugin : public igInsightPlugin {
public:
    igSmartPointer<beNDMWAfsSetup> _afsSetup;      /* +8 */
    igSmartPointer<beNDMWStageCtl> _stageCtl;      /* +12 */
    igSmartPointer<beNDMWPanelWaza> _panelWaza;    /* +16 */
    igSmartPointer<beNDMWLogo> _logo;              /* +20 */
    igSmartPointer<beNDMWTitle2> _title2;          /* +24 */
    igSmartPointer<beNDMWLoadCtrl2> _loadCtrl2;    /* +28 */
    igSmartPointer<beNDMWLoadIntf2> _loadIntf2;    /* +32 */
    igSmartPointer<beNDMWSaveCtrl> _saveCtrl;      /* +36 */
    igSmartPointer<beNDMWSaveIntf> _saveIntf;      /* +40 */
    igSmartPointer<beNDMWGameRam> _gameRam;        /* +44 */
    igSmartPointer<beNDMWStatus> _status;          /* +48 */
    igSmartPointer<beNDMWMdlPlayer> _mdlPlayer;    /* +52 */
    igSmartPointer<beNDMWMdlPlayer2> _mdlPlayer2;  /* +56 */
    igSmartPointer<beNDMWMdlPBullet> _mdlPBullet;  /* +60 */
    igSmartPointer<beNDMWMdlEnemy> _mdlEnemy;      /* +64 */
    igSmartPointer<beNDMWMdlEBullet> _mdlEBullet;  /* +68 */
    igSmartPointer<beNDMWMdlObject> _mdlObject;    /* +72 */
    igSmartPointer<beNDMWMdlItem> _mdlItem;        /* +76 */
    igSmartPointer<beNDMWMdlEffect> _mdlEffect;    /* +80 */
    igSmartPointer<beNDMWMdlMapBase> _mdlMapBase;  /* +84 */
    igSmartPointer<beNDMWMdlMapCursor> _mdlMapCursor; /* +88 */
    IG_OBJECT_DEFINE(libNdmwRuntimePlugin)
    static igMetaField *k_afsSetup;
    static igMetaField *k_stageCtl;
    static igMetaField *k_panelWaza;
    static igMetaField *k_logo;
    static igMetaField *k_title2;
    static igMetaField *k_loadCtrl2;
    static igMetaField *k_loadIntf2;
    static igMetaField *k_saveCtrl;
    static igMetaField *k_saveIntf;
    static igMetaField *k_gameRam;
    static igMetaField *k_status;
    static igMetaField *k_mdlPlayer;
    static igMetaField *k_mdlPlayer2;
    static igMetaField *k_mdlPBullet;
    static igMetaField *k_mdlEnemy;
    static igMetaField *k_mdlEBullet;
    static igMetaField *k_mdlObject;
    static igMetaField *k_mdlItem;
    static igMetaField *k_mdlEffect;
    static igMetaField *k_mdlMapBase;
    static igMetaField *k_mdlMapCursor;
    virtual void registerPlugin(igInsightCore *insight);
    virtual void unregisterPlugin(igInsightCore *insight);
};
}
}

#endif
