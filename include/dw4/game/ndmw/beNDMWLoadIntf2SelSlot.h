#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2SELSLOT_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2SELSLOT_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* beNDMWLoadIntf2SelSlot::_st0: which of open, updateSelection and close is running. */
enum SelSlotState {
    SELSLOT_OPEN = 0,
    SELSLOT_SELECT = 1,
    SELSLOT_CLOSE = 2
};

/* Screen: choose the slot of the memory card. 92 bytes. */
class beNDMWLoadIntf2SelSlot : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    bePadManager *_padManager;                     /* +20 */
    beNDMWLoadIntf2ComMdlCtrl *_comMdlCtrl;        /* +24 */
    beNDMWLoadIntf2TextOrder *_textOrder;          /* +28 */
    beNDMWLoadCtrl2CommonIntf *_commonIntf;        /* +32 */
    int _kindHard;                                 /* +36 */
    int _oldPadData;                               /* +40 */
    int _selMax;                                   /* +44 */
    int _ramNo;                                    /* +48 */
    bool _isOpen;                                  /* +52 */
    bool _isSelect;                                /* +53 */
    bool _isCansel;                                /* +54 */
    bool _isReOpenReq;                             /* +55 */
    bool _isEnd;                                   /* +56 */
    char _pad57[3];
    int _selPoint;                                 /* +60 */
    int _mcSelPoint;                               /* +64 */
    int _mode;                                     /* +68 */
    int _mcStat;                                   /* +72 */
    int _st0;                                      /* +76 */
    int _st1;                                      /* +80 */
    int _st2;                                      /* +84 */
    int _st3;                                      /* +88 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2SelSlot)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_padManager;
    static igMetaField *k_comMdlCtrl;
    static igMetaField *k_textOrder;
    static igMetaField *k_commonIntf;
    static igMetaField *k_kindHard;
    static igMetaField *k_oldPadData;
    static igMetaField *k_selMax;
    static igMetaField *k_ramNo;
    static igMetaField *k_isOpen;
    static igMetaField *k_isSelect;
    static igMetaField *k_isCansel;
    static igMetaField *k_isReOpenReq;
    static igMetaField *k_isEnd;
    static igMetaField *k_selPoint;
    static igMetaField *k_mcSelPoint;
    static igMetaField *k_mode;
    static igMetaField *k_mcStat;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    void reset();
    void init();
    bool open(int selPoint);
    bool updateSelection(bool usePad, bool checkDone);
    void publishCursor();
    bool close();
    void refreshSlotMarks(int lostEntry);
};
}
}

#endif
