#ifndef DW4_GAME_BEHITLANDMODELORDER_H
#define DW4_GAME_BEHITLANDMODELORDER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beHitLandResultDataList.h"
#include "dw4/maths/igRayList.h"
#include "dw4/maths/igVec3f.h"

class igHit;

namespace Gap {
namespace Bec {
/* One question to the walls and floors: the rays to test, what kinds count, and what was hit. 60 bytes. */
class beHitLandModelOrder : public igObject {
public:
    igVec3f _raymax;                               /* +8 */
    igVec3f _raymin;                               /* +20 */
    igStringRef _infoName;                         /* +32 */
    int _ramNo;                                    /* +36 */
    int _kind;                                     /* +40 */
    int _rayCount;                                 /* +44 */
    igSmartPointer<igRayList> _rayList;            /* +48 */
    int _hitdataCount;                             /* +52 */
    igSmartPointer<beHitLandResultDataList> _hitdataList; /* +56 */
    IG_OBJECT_DEFINE(beHitLandModelOrder)
    static igMetaField *k_infoName;
    static igMetaField *k_ramNo;
    static igMetaField *k_kind;
    static igMetaField *k_raymax;
    static igMetaField *k_raymin;
    static igMetaField *k_rayCount;
    static igMetaField *k_rayList;
    static igMetaField *k_hitdataCount;
    static igMetaField *k_hitdataList;
    virtual void addRay(const igVec3f &start, const igVec3f &end);
    virtual void addHitResult(igHit *hit);
    void reset();
};
}
}

#endif
