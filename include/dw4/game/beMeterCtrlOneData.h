#ifndef DW4_GAME_BEMETERCTRLONEDATA_H
#define DW4_GAME_BEMETERCTRLONEDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beMeterCtrlNode.h"

namespace Gap {
namespace Bec {
/* One bar or number: its value, its highest value and what it shows at the moment. 72 bytes. */
class beMeterCtrlOneData : public igNamedObject {
public:
    igSmartPointer<beMeterCtrlNode> _node;         /* +12 */
    float _maxValueF;                              /* +16 */
    float _ratioTimeValueF;                        /* +20 */
    float _addMaxValueF;                           /* +24 */
    float _nowValueF;                              /* +28 */
    float _dspValueF;                              /* +32 */
    char _pad36[4];
    long long _nonZeroTimeL;                       /* +40 */
    long long _nonMaxTimeL;                        /* +48 */
    int _ketaKazu;                                 /* +56 */
    bool _isChange;                                /* +60 */
    bool _isZeroSupp;                              /* +61 */
    bool _isNotchMode;                             /* +62 */
    char _pad63[1];
    igSmartPointer<beDataObjInt> _hp;              /* +64 */
    igSmartPointer<beDataObjInt> _mHp;             /* +68 */
    IG_OBJECT_DEFINE(beMeterCtrlOneData)
private:
    static igMetaField *k_node;
public:
    static igMetaField *k_maxValueF;
    static igMetaField *k_ratioTimeValueF;
    static igMetaField *k_addMaxValueF;
    static igMetaField *k_nowValueF;
    static igMetaField *k_dspValueF;
    static igMetaField *k_nonZeroTimeL;
    static igMetaField *k_nonMaxTimeL;
    static igMetaField *k_ketaKazu;
    static igMetaField *k_isChange;
    static igMetaField *k_isZeroSupp;
    static igMetaField *k_isNotchMode;
    static igMetaField *k_hp;
    static igMetaField *k_mHp;
};
}
}

#endif
