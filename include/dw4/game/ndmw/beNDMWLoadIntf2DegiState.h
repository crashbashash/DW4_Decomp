#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2DEGISTATE_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2DEGISTATE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* How the status window goes: simply closed, or closed as the answer to it, with the look of a choice or of a cancel. */
enum StatusCloseKind { CLOSE_PLAIN, CLOSE_CONFIRMED, CLOSE_CANCELLED };

/* A window with the values of a saved Digimon. 68 bytes. */
class beNDMWLoadIntf2DegiState : public igObject {
public:
    beMessenger *_messenger;                       /* +8 */
    beNDMWLoadIntf2ComMdlCtrl *_comMdlCtrl;        /* +12 */
    beNDMWLoadIntf2TextOrder *_textOrder;          /* +16 */
    beNDMWLoadCtrl2CommonIntf *_commonIntf;        /* +20 */
    int _plNo;                                     /* +24 */
    int _dispPos;                                  /* +28 */
    bool _isEnd;                                   /* +32 */
    bool _isAnmEnd;                                /* +33 */
    char _pad34[2];
    int _closeKind;                                /* +36 */
    int _kind;                                     /* +40 */
    int _dataNo;                                   /* +44 */
    bool _isUseData;                               /* +48 */
    char _pad49[3];
    int _st0;                                      /* +52 */
    int _st1;                                      /* +56 */
    int _st2;                                      /* +60 */
    int _st3;                                      /* +64 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2DegiState)
private:
    static igMetaField *k_comMdlCtrl;
public:
    static igMetaField *k_textOrder;
    static igMetaField *k_commonIntf;
    static igMetaField *k_messenger;
    static igMetaField *k_plNo;
    static igMetaField *k_dispPos;
    static igMetaField *k_isEnd;
    static igMetaField *k_isAnmEnd;
    static igMetaField *k_closeKind;
    static igMetaField *k_kind;
    static igMetaField *k_dataNo;
    static igMetaField *k_isUseData;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    void init(int plNo, beNDMWLoadCtrl2CommonIntf *commonIntf, beNDMWLoadIntf2TextOrder *textOrder, beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl, beMessenger *messenger, int dispPos);
    void requestOpen(int kind, int dataNo);
    void requestChange(int kind, int dataNo);
    void requestClose(int closeKind);
    void requestConfirmClose();
    void drawStatusText();
    void clearStatusText();
    bool update();
};
}
}

#endif
