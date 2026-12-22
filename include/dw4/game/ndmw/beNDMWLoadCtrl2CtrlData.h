#ifndef DW4_GAME_NDMW_BENDMWLOADCTRL2CTRLDATA_H
#define DW4_GAME_NDMW_BENDMWLOADCTRL2CTRLDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 36 bytes */
class beNDMWLoadCtrl2CtrlData : public beBaseInfoData {
public:
    bool _isTitle;                                 /* +16 */
    char _pad17[3];
    int _st0;                                      /* +20 */
    int _st1;                                      /* +24 */
    int _st2;                                      /* +28 */
    int _st3;                                      /* +32 */
    IG_OBJECT_DEFINE(beNDMWLoadCtrl2CtrlData)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isTitle;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    inline int getSt1() const { return _st1; }
};
}
}

#endif
