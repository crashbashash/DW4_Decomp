#ifndef DW4_GAME_BEHITLANDRESULTDATA_H
#define DW4_GAME_BEHITLANDRESULTDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/scenegraph/igHit.h"

namespace Gap {
namespace Bec {
/* One hit of a ray: where, and on which piece. 88 bytes. */
class beHitLandResultData : public igObject {
public:
    igStringRef _infoName;                         /* +8 */
    int _ramNo;                                    /* +12 */
    igHit _hit;                                    /* +16 */
    IG_OBJECT_DEFINE(beHitLandResultData)
private:
    static igMetaField *k_infoName;
public:
    static igMetaField *k_ramNo;
    inline void setHit(const igHit &hit) { _hit = hit; }
};
}
}

#endif
