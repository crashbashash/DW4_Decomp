#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2CHRDATASEL_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2CHRDATASEL_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Screen: make a new Digimon or call a saved one. 76 bytes. */
class beNDMWLoadIntf2ChrDataSel : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    bePadManager *_padManager;                     /* +20 */
    beNDMWLoadIntf2ComMdlCtrl *_comMdlCtrl;        /* +24 */
    beNDMWLoadCtrl2CommonIntf *_commonIntf;        /* +28 */
    int _kindHard;                                 /* +32 */
    int _oldPadData;                               /* +36 */
    int _selMax;                                   /* +40 */
    int _ramNo;                                    /* +44 */
    bool _isCansel;                                /* +48 */
    bool _isEnd;                                   /* +49 */
    char _pad50[2];
    int _selPoint;                                 /* +52 */
    int _mcSelPoint;                               /* +56 */
    int _st0;                                      /* +60 */
    int _st1;                                      /* +64 */
    int _st2;                                      /* +68 */
    int _st3;                                      /* +72 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2ChrDataSel)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_padManager;
    static igMetaField *k_comMdlCtrl;
    static igMetaField *k_commonIntf;
    static igMetaField *k_kindHard;
    static igMetaField *k_oldPadData;
    static igMetaField *k_selMax;
    static igMetaField *k_ramNo;
    static igMetaField *k_isCansel;
    static igMetaField *k_isEnd;
    static igMetaField *k_selPoint;
    static igMetaField *k_mcSelPoint;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
};
}
}

#endif
