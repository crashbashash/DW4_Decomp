#ifndef DW4_GAME_BEMODELCTRLINFODATAHIT_H
#define DW4_GAME_BEMODELCTRLINFODATAHIT_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABoxList.h"

namespace Gap {
namespace Bec {
/* Where a kind of model can be hit, and by whom. 28 bytes. */
class beModelCtrlInfoDataHit : public beBaseInfoData {
public:
    bool _isHitPlayerBullet;                       /* +16 */
    bool _isHitEnemyBullet;                        /* +17 */
    char _pad18[2];
    igSmartPointer<igAABoxList> _hitBulletAABoxList; /* +20 */
    bool _isHitPlayerTalk;                         /* +24 */
    char _pad25[3];
    IG_OBJECT_DEFINE(beModelCtrlInfoDataHit)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isHitPlayerBullet;
    static igMetaField *k_isHitEnemyBullet;
    static igMetaField *k_hitBulletAABoxList;
    static igMetaField *k_isHitPlayerTalk;
};
}
}

#endif
