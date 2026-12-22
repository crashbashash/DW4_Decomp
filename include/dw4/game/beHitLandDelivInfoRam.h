#ifndef DW4_GAME_BEHITLANDDELIVINFORAM_H
#define DW4_GAME_BEHITLANDDELIVINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Bec {
/* One model as the walls and floors see it: its width, how high it can step, and where it stood last. 104 bytes. */
class beHitLandDelivInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<igTransform> _transform;        /* +44 */
    int _checkFlag;                                /* +48 */
    float _halfWidth;                              /* +52 */
    float _upRange;                                /* +56 */
    float _downRange;                              /* +60 */
    igVec3f _pos;                                  /* +64 */
    igVec3f _oldPos;                               /* +76 */
    igVec3f _landPos;                              /* +88 */
    bool _landPosOK;                               /* +100 */
    char _pad101[3];
    IG_OBJECT_DEFINE(beHitLandDelivInfoRam)
    static igMetaField *k_transform;
    static igMetaField *k_checkFlag;
    static igMetaField *k_halfWidth;
    static igMetaField *k_upRange;
    static igMetaField *k_downRange;
    static igMetaField *k_pos;
    static igMetaField *k_oldPos;
    static igMetaField *k_landPos;
    static igMetaField *k_landPosOK;
};
}
}

#endif
