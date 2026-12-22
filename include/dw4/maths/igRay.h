#ifndef DW4_MATHS_IGRAY_H
#define DW4_MATHS_IGRAY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Math {
/* A line of a given length from a point in a direction. 36 bytes. */
class igRay : public igObject {
public:
    enum ISET_SIDES { FRONT_SIDE, BACK_SIDE, BOTH_SIDES };
    igVec3f _pos;                                  /* +8 */
    igVec3f _dir;                                  /* +20 */
    float _len;                                    /* +32 */
    IG_OBJECT_DEFINE(igRay)
private:
    static igMetaField *k_pos;
    static igMetaField *k_dir;
    static igMetaField *k_len;
public:
    void transform(const igMatrix44f &mat);
    void make(const igVec3f &start, const igVec3f &end);
    inline void getEndPoint(igVec3f &end) const { end.addScaled(_pos, _len, _dir); }
};
}
}

#endif
