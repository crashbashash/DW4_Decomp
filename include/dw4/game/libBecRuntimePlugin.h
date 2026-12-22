#ifndef DW4_GAME_LIBBECRUNTIMEPLUGIN_H
#define DW4_GAME_LIBBECRUNTIMEPLUGIN_H

#include "dw4/insight/igInsightPlugin.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/be.h"
#include "dw4/game/beAction2.h"
#include "dw4/game/beActionStarter.h"
#include "dw4/game/beBkColor.h"
#include "dw4/game/beCameraCtrl.h"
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
#include "dw4/game/beMemory.h"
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

namespace Gap {
namespace Bec {
/* Creates the game's general managers and gives them to the engine. 164 bytes. */
class libBecRuntimePlugin : public igInsightPlugin {
public:
    igSmartPointer<beParticleCtrl2> _particleCtrl2; /* +8 */
    igSmartPointer<beLua> _luaManager;             /* +12 */
    igSmartPointer<beMatCtrl> _matCtrl;            /* +16 */
    igSmartPointer<beSelectCtrl> _selectCtrl;      /* +20 */
    igSmartPointer<beWaterPlain> _waterPlain;      /* +24 */
    igSmartPointer<beAction2> _action2;            /* +28 */
    igSmartPointer<beMeterCtrl> _meterCtrl;        /* +32 */
    igSmartPointer<beTargetObj> _targetObj;        /* +36 */
    igSmartPointer<beWeapon> _weapon;              /* +40 */
    igSmartPointer<beCameraCtrl> _cameraCtrl;      /* +44 */
    igSmartPointer<bePoint01> _point01;            /* +48 */
    igSmartPointer<beBkColor> _bkColor;            /* +52 */
    igSmartPointer<beChangePosTransform> _cpTransform; /* +56 */
    igSmartPointer<beShadow01> _shadow01;          /* +60 */
    igSmartPointer<beGenerater> _generater;        /* +64 */
    igSmartPointer<beHitLandModel> _hitLandModel;  /* +68 */
    igSmartPointer<beHitLandDeliv> _hitLandDeliv;  /* +72 */
    igSmartPointer<beSound> _sound;                /* +76 */
    igSmartPointer<beSeCtl> _seCtl;                /* +80 */
    igSmartPointer<beActionStarter> _actionStarter; /* +84 */
    igSmartPointer<beLayerCtl> _layerCtl;          /* +88 */
    igSmartPointer<beFont> _font;                  /* +92 */
    igSmartPointer<beSwitchCtrl> _switchCtrl;      /* +96 */
    igSmartPointer<beLightCtrl> _lightCtrl;        /* +100 */
    igSmartPointer<beNumberCtrl> _numberCtrl;      /* +104 */
    igSmartPointer<beStaticInfoCtl> _staticInfoCtl; /* +108 */
    igSmartPointer<beMovie> _movie;                /* +112 */
    igSmartPointer<beDBManager> _dbManager;        /* +116 */
    igSmartPointer<beSaveUtil> _saveUtil;          /* +120 */
    igSmartPointer<beTextureCtrl> _textureCtrl;    /* +124 */
    igSmartPointer<beSystem> _system;              /* +128 */
    igSmartPointer<beMessenger> _messenger;        /* +132 */
    igSmartPointer<beFileListInfoManager> _fileList; /* +136 */
    igSmartPointer<bePadManager> _padManager;      /* +140 */
    igSmartPointer<beCri> _cri;                    /* +144 */
    igSmartPointer<be> _luaInterface;              /* +148 */
    igSmartPointer<beDemoManager> _demoManager;    /* +152 */
    igSmartPointer<beTimer> _timer;                /* +156 */
    igSmartPointer<beMemory> _memory;              /* +160 */
    IG_OBJECT_DEFINE(libBecRuntimePlugin)
    static igMetaField *k_particleCtrl2;
    static igMetaField *k_luaManager;
    static igMetaField *k_matCtrl;
    static igMetaField *k_selectCtrl;
    static igMetaField *k_waterPlain;
    static igMetaField *k_action2;
    static igMetaField *k_meterCtrl;
    static igMetaField *k_targetObj;
    static igMetaField *k_weapon;
    static igMetaField *k_cameraCtrl;
    static igMetaField *k_point01;
    static igMetaField *k_bkColor;
    static igMetaField *k_cpTransform;
    static igMetaField *k_shadow01;
    static igMetaField *k_generater;
    static igMetaField *k_hitLandModel;
    static igMetaField *k_hitLandDeliv;
    static igMetaField *k_sound;
    static igMetaField *k_seCtl;
    static igMetaField *k_actionStarter;
    static igMetaField *k_layerCtl;
    static igMetaField *k_font;
    static igMetaField *k_switchCtrl;
    static igMetaField *k_lightCtrl;
    static igMetaField *k_numberCtrl;
    static igMetaField *k_staticInfoCtl;
    static igMetaField *k_movie;
    static igMetaField *k_dbManager;
    static igMetaField *k_saveUtil;
    static igMetaField *k_textureCtrl;
    static igMetaField *k_system;
    static igMetaField *k_messenger;
    static igMetaField *k_fileList;
    static igMetaField *k_padManager;
    static igMetaField *k_cri;
    static igMetaField *k_luaInterface;
    static igMetaField *k_demoManager;
    static igMetaField *k_timer;
    static igMetaField *k_memory;
    virtual void registerPlugin(igInsightCore *insight);
    virtual void unregisterPlugin(igInsightCore *insight);
};
}
}

#endif
