#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2DIFFSELECT_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2DIFFSELECT_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Screen: choose the difficulty, out of two or three. 76 bytes. */
class beNDMWLoadIntf2Diffselect : public beBaseInfoData {
public:
    int _selectPoint;                              /* +16 */
    int _maxSel;                                   /* +20 */
    int _plNo;                                     /* +24 */
    int _result;                                   /* +28 */
    int _kind;                                     /* +32 */
    bool _isEnd;                                   /* +36 */
    bool _isCancel;                                /* +37 */
    char _pad38[2];
    bePadManager *_padManager;                     /* +40 */
    beNDMWLoadIntf2ComMdlCtrl *_comMdlCtrl;        /* +44 */
    beNDMWLoadIntf2TextOrder *_textOrder;          /* +48 */
    beNDMWLoadCtrl2CommonIntf *_commonIntf;        /* +52 */
    beNDMWLoadIntf2MesWin *_mesWin;                /* +56 */
    int _st0;                                      /* +60 */
    int _st1;                                      /* +64 */
    int _st2;                                      /* +68 */
    int _st3;                                      /* +72 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2Diffselect)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_selectPoint;
    static igMetaField *k_maxSel;
    static igMetaField *k_plNo;
    static igMetaField *k_result;
    static igMetaField *k_kind;
    static igMetaField *k_isEnd;
    static igMetaField *k_isCancel;
    static igMetaField *k_padManager;
    static igMetaField *k_comMdlCtrl;
    static igMetaField *k_textOrder;
    static igMetaField *k_commonIntf;
    static igMetaField *k_mesWin;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    void init(int kind, int plNo);
    bool update(bool usePad);
};
}
}

#endif
