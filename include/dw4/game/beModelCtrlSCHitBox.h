#ifndef DW4_GAME_BEMODELCTRLSCHITBOX_H
#define DW4_GAME_BEMODELCTRLSCHITBOX_H

#include "dw4/game/beModelCtrlSubComBase.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* A hit box while it is out. 60 bytes. */
class beModelCtrlSCHitBox : public beModelCtrlSubComBase {
public:
    int _kind;                                     /* +20 */
    int _bulletMode;                               /* +24 */
    float _endFrame;                               /* +28 */
    igVec3f _offset;                               /* +32 */
    igVec3f _boxSize;                              /* +44 */
    bool _isPositionLock;                          /* +56 */
    char _pad57[3];
    IG_OBJECT_DEFINE(beModelCtrlSCHitBox)
    static igMetaField *k_kind;
    static igMetaField *k_bulletMode;
    static igMetaField *k_endFrame;
    static igMetaField *k_offset;
    static igMetaField *k_boxSize;
    static igMetaField *k_isPositionLock;
    virtual bool start(beBaseInfoRam *ram, int frames);
    virtual bool update(beBaseInfoRam *ram, int frames);
    inline const igVec3f &getOffset() const { return _offset; }
    inline const igVec3f &getBoxSize() const { return _boxSize; }
};
}
}

#endif
