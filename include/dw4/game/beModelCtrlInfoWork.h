#ifndef DW4_GAME_BEMODELCTRLINFOWORK_H
#define DW4_GAME_BEMODELCTRLINFOWORK_H

#include "dw4/support/gap_classes.h"
#include <string.h>
#include "dw4/core/igObject.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beModelCtrlData.h"
#include "dw4/game/beModelCtrlInfoAI.h"
#include "dw4/game/beModelCtrlInfoDataTrc.h"
#include "dw4/game/beModelCtrlInfoHitBody.h"
#include "dw4/game/beModelCtrlInfoRideOn.h"
#include "dw4/game/beModelCtrlMoveObjectList.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/game/beModelCtrlSubCom.h"
#include "dw4/maths/igAABox.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igGroup.h"

namespace Gap {
namespace Bec {
/* A running model: its hit points, its sequence, its movement, what it stands on and what a hit does. 236 bytes. */
class beModelCtrlInfoWork : public igObject {
public:
    igSmartPointer<beDataObjInt> _mHp;             /* +8 */
    igSmartPointer<beDataObjInt> _hp;              /* +12 */
    int _recNo;                                    /* +16 */
    igStringRef _seqCodeName;                      /* +20 */
    igSmartPointer<beModelCtrlData> _comData;      /* +24 */
    int _comIndex;                                 /* +28 */
    int _comLabelCount;                            /* +32 */
    igSmartPointer<igStringRefList> _labelSeqList; /* +36 */
    igSmartPointer<igStringRefList> _labelNameList; /* +40 */
    igSmartPointer<igIntList> _labelOffsetList;    /* +44 */
    igStringRef _luaBHit;                          /* +48 */
    igStringRef _luaWHit;                          /* +52 */
    igStringRef _luaFHit;                          /* +56 */
    int _ctrlSt0;                                  /* +60 */
    int _ctrlSt1;                                  /* +64 */
    bool _isOnCtrl;                                /* +68 */
    bool _isOnFreeze;                              /* +69 */
    char _pad70[2];
    igSmartPointer<igFloatList> _pdMoveDataList;   /* +72 */
    igStringRef _wCheckName;                       /* +76 */
    igSmartPointer<beModelCtrlInfoAI> _aI;         /* +80 */
    float _aIHOffsetY;                             /* +84 */
    igStringRef _targetMode;                       /* +88 */
    igStringRef _targetKind;                       /* +92 */
    igStringRef _targetSpc1;                       /* +96 */
    igVec3f _targetPos;                            /* +100 */
    bool _keyInput;                                /* +112 */
    char _pad113[3];
    igStringRef _keyEventName;                     /* +116 */
    bool _isHitCheck;                              /* +120 */
    char _pad121[3];
    float _mutekiCount;                            /* +124 */
    igVec3f _targetDirection;                      /* +128 */
    igVec3f _directionLimiter;                     /* +140 */
    igVec3f _direction;                            /* +152 */
    float _svLODHighRange;                         /* +164 */
    bool _isPosLock;                               /* +168 */
    char _pad169[3];
    igSmartPointer<beModelCtrlNode2> _posLockNode; /* +172 */
    igSmartPointer<beModelCtrlInfoDataTrc> _posLockTrc; /* +176 */
    igStringRef _posLockModelName;                 /* +180 */
    igStringRef _posLockBoneName;                  /* +184 */
    igVec3f _posLockOffset;                        /* +188 */
    igSmartPointer<beModelCtrlMoveObjectList> _moveObjectList; /* +200 */
    igSmartPointer<beModelCtrlInfoRideOn> _rideOnData; /* +204 */
    igSmartPointer<igGroup> _debugHitBoxNode;      /* +208 */
    igSmartPointer<beModelCtrlInfoHitBody> _hitBody; /* +212 */
    bool _isWallCheck;                             /* +216 */
    bool _isFloorCheck;                            /* +217 */
    bool _isFallCheck;                             /* +218 */
    char _pad219[1];
    igStringRef _hitParentName;                    /* +220 */
    int _hitParentRamNo;                           /* +224 */
    igSmartPointer<beModelCtrlSubCom> _subCommand; /* +228 */
    igSmartPointer<igAABox> _baseAABox;            /* +232 */
    IG_OBJECT_DEFINE(beModelCtrlInfoWork)
    static igMetaField *k_mHp;
    static igMetaField *k_hp;
    static igMetaField *k_recNo;
    static igMetaField *k_seqCodeName;
    static igMetaField *k_comData;
    static igMetaField *k_comIndex;
    static igMetaField *k_comLabelCount;
    static igMetaField *k_labelSeqList;
    static igMetaField *k_labelNameList;
    static igMetaField *k_labelOffsetList;
    static igMetaField *k_luaBHit;
    static igMetaField *k_luaWHit;
    static igMetaField *k_luaFHit;
    static igMetaField *k_ctrlSt0;
    static igMetaField *k_ctrlSt1;
    static igMetaField *k_isOnCtrl;
    static igMetaField *k_isOnFreeze;
    static igMetaField *k_pdMoveDataList;
    static igMetaField *k_wCheckName;
    static igMetaField *k_aI;
    static igMetaField *k_aIHOffsetY;
    static igMetaField *k_targetMode;
    static igMetaField *k_targetKind;
    static igMetaField *k_targetSpc1;
    static igMetaField *k_targetPos;
    static igMetaField *k_keyInput;
    static igMetaField *k_keyEventName;
    static igMetaField *k_isHitCheck;
    static igMetaField *k_mutekiCount;
    static igMetaField *k_targetDirection;
    static igMetaField *k_directionLimiter;
    static igMetaField *k_direction;
    static igMetaField *k_svLODHighRange;
    static igMetaField *k_isPosLock;
    static igMetaField *k_posLockNode;
    static igMetaField *k_posLockTrc;
    static igMetaField *k_posLockModelName;
    static igMetaField *k_posLockBoneName;
    static igMetaField *k_posLockOffset;
    static igMetaField *k_moveObjectList;
    static igMetaField *k_rideOnData;
    static igMetaField *k_debugHitBoxNode;
    static igMetaField *k_hitBody;
    static igMetaField *k_isWallCheck;
    static igMetaField *k_isFloorCheck;
    static igMetaField *k_isFallCheck;
    static igMetaField *k_hitParentName;
    static igMetaField *k_hitParentRamNo;
    static igMetaField *k_subCommand;
    static igMetaField *k_baseAABox;
    inline void setSeqCodeName(const char *seqCodeNameParam) { _seqCodeName = seqCodeNameParam; }
    inline void setLuaBHit(const char *luaBHitParam) { _luaBHit = luaBHitParam; }
    inline void setLuaWHit(const char *luaWHitParam) { _luaWHit = luaWHitParam; }
    inline void setLuaFHit(const char *luaFHitParam) { _luaFHit = luaFHitParam; }
    inline void setWCheckName(const char *wCheckNameParam) { _wCheckName = wCheckNameParam; }
    inline void setKeyEventName(const char *keyEventNameParam) { _keyEventName = keyEventNameParam; }
    inline void setPosLockModelName(const char *posLockModelNameParam) { _posLockModelName = posLockModelNameParam; }
    inline void setPosLockBoneName(const char *posLockBoneNameParam) { _posLockBoneName = posLockBoneNameParam; }
    inline void setHitParentName(const char *hitParentNameParam) { _hitParentName = hitParentNameParam; }
    inline beModelCtrlInfoRideOn *getRideOnData() const { return _rideOnData; }
    inline const igVec3f &getTargetDirection() const { return _targetDirection; }
    inline igVec3f &getDirectionLimiter() { return _directionLimiter; }
    inline const igVec3f &getDirection() const { return _direction; }
};
}
}

namespace Gap {
namespace Bec {
/* Whether the model with this work is in the sequence `sequence`. The work's own type is a parameter: through the base
 * class beModelCtrlInfoWork, beNDMWMdlPEBase::checkStatusSequence comes out 8 bytes longer. */
template <class T> static inline bool isInSequence(T *work, const char *sequence) { return strcmp(work->_seqCodeName, sequence) == 0; }

}
}

#endif
