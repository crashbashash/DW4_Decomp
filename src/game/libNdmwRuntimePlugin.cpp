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
    _loadCtrl2.p = (beNDMWLoadCtrl2 *)Gap::Bec::beNDMWLoadCtrl2::_instantiateFromPool(pool);
    pool = pluginPool(this);
    _loadIntf2.release();
    _loadIntf2.p = (beNDMWLoadIntf2 *)Gap::Bec::beNDMWLoadIntf2::_instantiateFromPool((igMemoryPool *)pool);
    _saveCtrl = beNDMWSaveCtrl::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _saveIntf.release();
    _saveIntf.p = (beNDMWSaveIntf *)Gap::Bec::beNDMWSaveIntf::_instantiateFromPool(pool);
    pool = pluginPool(this);
    _gameRam.release();
    _gameRam.p = (beNDMWGameRam *)beNDMWGameRam_CreateInstance((int)pool);
    _status = beNDMWStatus::_instantiateRefFromPool(pluginPool(this));
    _mdlPlayer = beNDMWMdlPlayer::_instantiateRefFromPool(pluginPool(this));
    _mdlPlayer2 = beNDMWMdlPlayer2::_instantiateRefFromPool(pluginPool(this));
    _mdlPBullet = beNDMWMdlPBullet::_instantiateRefFromPool(pluginPool(this));
    _mdlEnemy = beNDMWMdlEnemy::_instantiateRefFromPool(pluginPool(this));
    _mdlEBullet = beNDMWMdlEBullet::_instantiateRefFromPool(pluginPool(this));
    _mdlObject = beNDMWMdlObject::_instantiateRefFromPool(pluginPool(this));
    _mdlItem = beNDMWMdlItem::_instantiateRefFromPool(pluginPool(this));
    _mdlEffect = beNDMWMdlEffect::_instantiateRefFromPool(pluginPool(this));
    _mdlMapBase = beNDMWMdlMapBase::_instantiateRefFromPool(pluginPool(this));
    _mdlMapCursor = beNDMWMdlMapCursor::_instantiateRefFromPool(pluginPool(this));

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
