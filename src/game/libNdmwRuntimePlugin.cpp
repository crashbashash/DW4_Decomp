#include "dw4/support/reflected.h"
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
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beMemoryPool.h"

static inline void addManager(Gap::Insight::igInsightCore *insight, Gap::Insight::igInfoManager *manager) {
    if (manager != 0) {
        insight->registerManager(manager);
    }
}

static inline void removeManager(Gap::Insight::igInsightCore *insight, Gap::Insight::igInfoManager *manager) {
    if (manager != 0) {
        insight->unRegisterManager(manager);
    }
}

namespace Gap {
namespace Bec {

/* Replaces every manager with a fresh instance, then registers them with the core. */
void libNdmwRuntimePlugin::registerPlugin(igInsightCore *insight) {
    igMemoryPoolView *pool;

    _afsSetup = beNDMWAfsSetup::_instantiateRefFromPool(pluginPool(this));
    _stageCtl = beNDMWStageCtl::_instantiateRefFromPool(pluginPool(this));
    _panelWaza = beNDMWPanelWaza::_instantiateRefFromPool(pluginPool(this));
    _logo = beNDMWLogo::_instantiateRefFromPool(pluginPool(this));
    _title2 = beNDMWTitle2::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _loadCtrl2.release();
    _loadCtrl2.p = (beNDMWLoadCtrl2 *)beNDMWLoadCtrl2_CreateInstance((int)pool);
    pool = pluginPool(this);
    _loadIntf2.release();
    _loadIntf2.p = (beNDMWLoadIntf2 *)beNDMWLoadIntf2_CreateInstance((int)pool);
    _saveCtrl = beNDMWSaveCtrl::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _saveIntf.release();
    _saveIntf.p = (beNDMWSaveIntf *)beNDMWSaveIntf_CreateInstance((int)pool);
    pool = pluginPool(this);
    _gameRam.release();
    _gameRam.p = (beNDMWGameRam *)beNDMWGameRam_CreateInstance((int)pool);
    _status = beNDMWStatus::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _mdlPlayer.release();
    _mdlPlayer.p = (beNDMWMdlPlayer *)beNDMWMdlPlayer_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlPlayer2.release();
    _mdlPlayer2.p = (beNDMWMdlPlayer2 *)beNDMWMdlPlayer2_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlPBullet.release();
    _mdlPBullet.p = (beNDMWMdlPBullet *)beNDMWMdlPBullet_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlEnemy.release();
    _mdlEnemy.p = (beNDMWMdlEnemy *)beNDMWMdlEnemy_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlEBullet.release();
    _mdlEBullet.p = (beNDMWMdlEBullet *)beNDMWMdlEBullet_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlObject.release();
    _mdlObject.p = (beNDMWMdlObject *)beNDMWMdlObject_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlItem.release();
    _mdlItem.p = (beNDMWMdlItem *)beNDMWMdlItem_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlEffect.release();
    _mdlEffect.p = (beNDMWMdlEffect *)beNDMWMdlEffect_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlMapBase.release();
    _mdlMapBase.p = (beNDMWMdlMapBase *)beNDMWMdlMapBase_CreateInstance((int)pool);
    pool = pluginPool(this);
    _mdlMapCursor.release();
    _mdlMapCursor.p = (beNDMWMdlMapCursor *)beNDMWMdlMapCursor_CreateInstance((int)pool);

    addManager(insight, _afsSetup);
    addManager(insight, _stageCtl);
    addManager(insight, _panelWaza);
    addManager(insight, _logo);
    addManager(insight, _title2);
    addManager(insight, (igInfoManager *)_loadCtrl2.p);
    addManager(insight, (igInfoManager *)_loadIntf2.p);
    addManager(insight, _saveCtrl);
    addManager(insight, (igInfoManager *)_saveIntf.p);
    addManager(insight, (igInfoManager *)_gameRam.p);
    addManager(insight, _status);
    addManager(insight, (igInfoManager *)_mdlPlayer2.p);
    addManager(insight, (igInfoManager *)_mdlPBullet.p);
    addManager(insight, (igInfoManager *)_mdlEBullet.p);
    addManager(insight, (igInfoManager *)_mdlObject.p);
    addManager(insight, (igInfoManager *)_mdlItem.p);
    addManager(insight, (igInfoManager *)_mdlEffect.p);
    addManager(insight, (igInfoManager *)_mdlMapBase.p);
    addManager(insight, (igInfoManager *)_mdlMapCursor.p);
    addManager(insight, (igInfoManager *)_mdlPlayer.p);
    addManager(insight, (igInfoManager *)_mdlEnemy.p);
}

void libNdmwRuntimePlugin::unregisterPlugin(igInsightCore *insight) {
    removeManager(insight, (igInfoManager *)_mdlMapCursor.p);
    removeManager(insight, (igInfoManager *)_mdlMapBase.p);
    removeManager(insight, (igInfoManager *)_mdlEffect.p);
    removeManager(insight, (igInfoManager *)_mdlItem.p);
    removeManager(insight, (igInfoManager *)_mdlObject.p);
    removeManager(insight, (igInfoManager *)_mdlEBullet.p);
    removeManager(insight, (igInfoManager *)_mdlEnemy.p);
    removeManager(insight, (igInfoManager *)_mdlPBullet.p);
    removeManager(insight, (igInfoManager *)_mdlPlayer2.p);
    removeManager(insight, (igInfoManager *)_mdlPlayer.p);
    removeManager(insight, _status);
    removeManager(insight, (igInfoManager *)_gameRam.p);
    removeManager(insight, _saveCtrl);
    removeManager(insight, (igInfoManager *)_saveIntf.p);
    removeManager(insight, (igInfoManager *)_loadIntf2.p);
    removeManager(insight, (igInfoManager *)_loadCtrl2.p);
    removeManager(insight, _title2);
    removeManager(insight, _logo);
    removeManager(insight, _panelWaza);
    removeManager(insight, _afsSetup);
    removeManager(insight, _stageCtl);
}
}
}
