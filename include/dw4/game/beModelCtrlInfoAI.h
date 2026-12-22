#ifndef DW4_GAME_BEMODELCTRLINFOAI_H
#define DW4_GAME_BEMODELCTRLINFOAI_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* An enemy's or a homing bullet's thoughts: what it does now, by which map, and how often it has turned. 36 bytes. */
class beModelCtrlInfoAI : public igObject {
public:
    igStringRef _seqName;                          /* +8 */
    int _mapNo;                                    /* +12 */
    igVec3f _worldPos;                             /* +16 */
    int _hStatus;                                  /* +28 */
    int _hCount;                                   /* +32 */
    IG_OBJECT_DEFINE(beModelCtrlInfoAI)
private:
    static igMetaField *k_seqName;
public:
    static igMetaField *k_mapNo;
    static igMetaField *k_worldPos;
    static igMetaField *k_hStatus;
    static igMetaField *k_hCount;
    inline void setSeqName(const char *seqNameParam) { _seqName = seqNameParam; }
};
}
}

#endif
