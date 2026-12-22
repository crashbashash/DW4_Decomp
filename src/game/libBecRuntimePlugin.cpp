#include "dw4/support/reflected.h"
#include "dw4/game/be.h"
#include "dw4/game/beAction2.h"
#include "dw4/game/beActionStarter.h"
#include "dw4/game/beBkColor.h"
#include "dw4/game/beChangePosTransform.h"
#include "dw4/game/beCri.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beDemoManager.h"
#include "dw4/game/beFileListInfoManager.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beGenerater.h"
#include "dw4/game/beHitLandDeliv.h"
#include "dw4/game/beHitLandModel.h"
#include "dw4/game/beLayerCtl.h"
#include "dw4/game/beLightCtrl.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMatCtrl.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beMeterCtrl.h"
#include "dw4/game/beMovie.h"
#include "dw4/game/beNumberCtrl.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beParticleCtrl2.h"
#include "dw4/game/bePoint01.h"
#include "dw4/game/beSaveUtil.h"
#include "dw4/game/beSeCtl.h"
#include "dw4/game/beSelectCtrl.h"
#include "dw4/game/beShadow01.h"
#include "dw4/game/beSound.h"
#include "dw4/game/beStaticInfoCtl.h"
#include "dw4/game/beSwitchCtrl.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/game/beTextureCtrl.h"
#include "dw4/game/beTimer.h"
#include "dw4/game/beWaterPlain.h"
#include "dw4/game/beWeapon.h"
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
void libBecRuntimePlugin::registerPlugin(igInsightCore *insight) {
    igMemoryPoolView *pool;

    _system = beSystem::_instantiateRefFromPool(pluginPool(this));
    _luaInterface = be::_instantiateRefFromPool(pluginPool(this));
    _messenger = beMessenger::_instantiateRefFromPool(pluginPool(this));
    _cri = beCri::_instantiateRefFromPool(pluginPool(this));
    _fileList = beFileListInfoManager::_instantiateRefFromPool(pluginPool(this));
    _padManager = bePadManager::_instantiateRefFromPool(pluginPool(this));
    _staticInfoCtl = beStaticInfoCtl::_instantiateRefFromPool(pluginPool(this));
    _dbManager = beDBManager::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _luaManager.release();
    _luaManager.p = (beLua *)beLua_CreateInstance((int)pool);
    _demoManager = beDemoManager::_instantiateRefFromPool(pluginPool(this));
    _bkColor = beBkColor::_instantiateRefFromPool(pluginPool(this));
    _sound = beSound::_instantiateRefFromPool(pluginPool(this));
    _seCtl = beSeCtl::_instantiateRefFromPool(pluginPool(this));
    pool = pluginPool(this);
    _waterPlain.release();
    _waterPlain.p = (beWaterPlain *)beWaterPlain_CreateInstance((int)pool);
    _layerCtl = beLayerCtl::_instantiateRefFromPool(pluginPool(this));
    _font = beFont::_instantiateRefFromPool(pluginPool(this));
    _movie = beMovie::_instantiateRefFromPool(pluginPool(this));
    _saveUtil = beSaveUtil::_instantiateRefFromPool(pluginPool(this));
    _cpTransform = beChangePosTransform::_instantiateRefFromPool(pluginPool(this));
    _hitLandModel = beHitLandModel::_instantiateRefFromPool(pluginPool(this));
    _hitLandDeliv = beHitLandDeliv::_instantiateRefFromPool(pluginPool(this));
    _selectCtrl = beSelectCtrl::_instantiateRefFromPool(pluginPool(this));
    _meterCtrl = beMeterCtrl::_instantiateRefFromPool(pluginPool(this));
    _targetObj = beTargetObj::_instantiateRefFromPool(pluginPool(this));
    _action2 = beAction2::_instantiateRefFromPool(pluginPool(this));
    _weapon = beWeapon::_instantiateRefFromPool(pluginPool(this));
    _cameraCtrl = beCameraCtrl::_instantiateRefFromPool(pluginPool(this));
    _shadow01 = beShadow01::_instantiateRefFromPool(pluginPool(this));
    _generater = beGenerater::_instantiateRefFromPool(pluginPool(this));
    _point01 = bePoint01::_instantiateRefFromPool(pluginPool(this));
    _matCtrl = beMatCtrl::_instantiateRefFromPool(pluginPool(this));
    _actionStarter = beActionStarter::_instantiateRefFromPool(pluginPool(this));
    _particleCtrl2 = beParticleCtrl2::_instantiateRefFromPool(pluginPool(this));
    _switchCtrl = beSwitchCtrl::_instantiateRefFromPool(pluginPool(this));
    _lightCtrl = beLightCtrl::_instantiateRefFromPool(pluginPool(this));
    _numberCtrl = beNumberCtrl::_instantiateRefFromPool(pluginPool(this));
    _textureCtrl = beTextureCtrl::_instantiateRefFromPool(pluginPool(this));
    _timer = beTimer::_instantiateRefFromPool(pluginPool(this));

    addManager(insight, _system);
    addManager(insight, _luaInterface);
    addManager(insight, _messenger);
    addManager(insight, _cri);
    addManager(insight, _fileList);
    addManager(insight, _padManager);
    addManager(insight, _staticInfoCtl);
    addManager(insight, _dbManager);
    addManager(insight, (igInfoManager *)_luaManager.p);
    addManager(insight, _demoManager);
    addManager(insight, _bkColor);
    addManager(insight, _sound);
    addManager(insight, _seCtl);
    addManager(insight, _layerCtl);
    addManager(insight, _font);
    addManager(insight, _movie);
    addManager(insight, _saveUtil);
    addManager(insight, (igInfoManager *)_waterPlain.p);
    addManager(insight, _cpTransform);
    addManager(insight, _hitLandModel);
    addManager(insight, _hitLandDeliv);
    addManager(insight, _selectCtrl);
    addManager(insight, _meterCtrl);
    addManager(insight, _targetObj);
    addManager(insight, _action2);
    addManager(insight, _weapon);
    addManager(insight, _cameraCtrl);
    addManager(insight, _shadow01);
    addManager(insight, _generater);
    addManager(insight, _point01);
    addManager(insight, _matCtrl);
    addManager(insight, _actionStarter);
    addManager(insight, _particleCtrl2);
    addManager(insight, _switchCtrl);
    addManager(insight, _lightCtrl);
    addManager(insight, _numberCtrl);
    addManager(insight, _textureCtrl);
    addManager(insight, _memory);
    addManager(insight, _timer);
}

void libBecRuntimePlugin::unregisterPlugin(igInsightCore *insight) {
    removeManager(insight, _system);
    removeManager(insight, _luaInterface);
    removeManager(insight, _messenger);
    removeManager(insight, _fileList);
    removeManager(insight, _cri);
    removeManager(insight, _padManager);
    removeManager(insight, _dbManager);
    removeManager(insight, _cpTransform);
    removeManager(insight, _hitLandModel);
    removeManager(insight, _hitLandDeliv);
    removeManager(insight, _selectCtrl);
    removeManager(insight, _targetObj);
    removeManager(insight, _meterCtrl);
    removeManager(insight, _action2);
    removeManager(insight, _weapon);
    removeManager(insight, _cameraCtrl);
    removeManager(insight, _shadow01);
    removeManager(insight, _generater);
    removeManager(insight, _point01);
    removeManager(insight, _bkColor);
    removeManager(insight, _sound);
    removeManager(insight, _seCtl);
    removeManager(insight, (igInfoManager *)_waterPlain.p);
    removeManager(insight, _matCtrl);
    removeManager(insight, _actionStarter);
    removeManager(insight, (igInfoManager *)_luaManager.p);
    removeManager(insight, _particleCtrl2);
    removeManager(insight, _layerCtl);
    removeManager(insight, _font);
    removeManager(insight, _demoManager);
    removeManager(insight, _switchCtrl);
    removeManager(insight, _lightCtrl);
    removeManager(insight, _numberCtrl);
    removeManager(insight, _staticInfoCtl);
    removeManager(insight, _movie);
    removeManager(insight, _saveUtil);
    removeManager(insight, _textureCtrl);
    removeManager(insight, _memory);
    removeManager(insight, _timer);
}
}
}
