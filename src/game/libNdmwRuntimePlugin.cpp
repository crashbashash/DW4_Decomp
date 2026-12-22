#include "dw4/game/libNdmwRuntimePlugin.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beMemoryPool.h"

static inline void addManager(igInsightCore *insight, igInfoManager *manager) {
    if (manager != 0) {
        insight->registerManager(manager);
    }
}

static inline void removeManager(igInsightCore *insight, igInfoManager *manager) {
    if (manager != 0) {
        insight->unRegisterManager(manager);
    }
}

namespace Gap {
namespace Bec {

/* Replaces every manager with a fresh instance, then registers them with the core. */
void libNdmwRuntimePlugin::registerPlugin(igInsightCore *insight) {
    igMemoryPool *pool;

    _afsSetup = beNDMWAfsSetup::_instantiateRefFromPool(pluginPool(this));
    _stageCtl = beNDMWStageCtl::_instantiateRefFromPool(pluginPool(this));
    _panelWaza = beNDMWPanelWaza::_instantiateRefFromPool(pluginPool(this));
    _logo = beNDMWLogo::_instantiateRefFromPool(pluginPool(this));
    _title2 = beNDMWTitle2::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _loadCtrl2 = beNDMWLoadCtrl2::_instantiateRefFromPool(pool);
    pool = pluginPool(this);
    _loadIntf2 = beNDMWLoadIntf2::_instantiateRefFromPool(pool);
    _saveCtrl = beNDMWSaveCtrl::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _saveIntf = beNDMWSaveIntf::_instantiateRefFromPool(pool);
    pool = pluginPool(this);
    _gameRam = beNDMWGameRam::_instantiateRefFromPool(pool);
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
    addManager(insight, _loadCtrl2.p);
    addManager(insight, _loadIntf2.p);
    addManager(insight, _saveCtrl);
    addManager(insight, _saveIntf.p);
    addManager(insight, (igInfoManager *)_gameRam.p);
    addManager(insight, _status);
    addManager(insight, _mdlPlayer2.p);
    addManager(insight, _mdlPBullet.p);
    addManager(insight, _mdlEBullet.p);
    addManager(insight, _mdlObject.p);
    addManager(insight, _mdlItem.p);
    addManager(insight, _mdlEffect.p);
    addManager(insight, _mdlMapBase.p);
    addManager(insight, _mdlMapCursor.p);
    addManager(insight, _mdlPlayer.p);
    addManager(insight, _mdlEnemy.p);
}

void libNdmwRuntimePlugin::unregisterPlugin(igInsightCore *insight) {
    removeManager(insight, _mdlMapCursor.p);
    removeManager(insight, _mdlMapBase.p);
    removeManager(insight, _mdlEffect.p);
    removeManager(insight, _mdlItem.p);
    removeManager(insight, _mdlObject.p);
    removeManager(insight, _mdlEBullet.p);
    removeManager(insight, _mdlEnemy.p);
    removeManager(insight, _mdlPBullet.p);
    removeManager(insight, _mdlPlayer2.p);
    removeManager(insight, _mdlPlayer.p);
    removeManager(insight, _status);
    removeManager(insight, (igInfoManager *)_gameRam.p);
    removeManager(insight, _saveCtrl);
    removeManager(insight, _saveIntf.p);
    removeManager(insight, _loadIntf2.p);
    removeManager(insight, _loadCtrl2.p);
    removeManager(insight, _title2);
    removeManager(insight, _logo);
    removeManager(insight, _panelWaza);
    removeManager(insight, _afsSetup);
    removeManager(insight, _stageCtl);
}
}
}
