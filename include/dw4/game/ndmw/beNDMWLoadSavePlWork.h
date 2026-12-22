#ifndef DW4_GAME_NDMW_BENDMWLOADSAVEPLWORK_H
#define DW4_GAME_NDMW_BENDMWLOADSAVEPLWORK_H

#include "dw4/support/gap_classes.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {

/* beNDMWLoadCtrl2CommonIntf::_intfStat, set by the first player's screen; nothing sets 2. */
enum IntfStat { INTF_RUNNING = 0, INTF_UNUSED = 2, INTF_ENDED = 3 };
/* _sysStat0: what a player's screens do. The screens run in STAGE_SCREENS, and beside a request to the memory card
 * (STAGE_WAIT) for the players who did not make it. */
enum PlayerStage {
    STAGE_SCREENS,
    STAGE_WAIT,
    STAGE_CLOSE,
    STAGE_SAVE_DATA,
    STAGE_SAVE_CARD,
    STAGE_LOAD_CARD,
    STAGE_CARD_ERROR,
    STAGE_CARD_DONE,
    STAGE_RESUME
};

/* _sysStat1 in STAGE_SAVE_CARD and STAGE_LOAD_CARD: getting a card ready and reading it. A card that another player uses
 * already is read no second time. */
enum CardStep {
    CARD_STEP_CHECK,
    CARD_STEP_ASK_CREATE,
    CARD_STEP_CREATE,
    CARD_STEP_ASK_FORMAT,
    CARD_STEP_FORMAT,
    CARD_STEP_ATTACH,
    CARD_STEP_READ,
    CARD_STEP_ASK_REPLACE
};

/* _utilReturn: what came of the card's stage, for the screen that started it. */
enum UtilReturn { UTIL_OK, UTIL_GIVEN_UP, UTIL_CARD_GONE, UTIL_OTHER_AREA, UTIL_FORMATTED };

/* What the step functions of beNDMWLoadCtrl2CommonIntf return; stepNoticeQuestion's failure is the answer no. */
enum StepResult { STEP_RUNNING, STEP_DONE, STEP_FAILED };

}
}

namespace Gap {
namespace Bec {
/* How far one player's job on the memory card has got, and whether he has joined and is ready. 52 bytes. */
class beNDMWLoadSavePlWork : public igObject {
public:
    int _sysCount0;                                /* +8 */
    bool _isEntry;                                 /* +12 */
    bool _isRdy;                                   /* +13 */
    bool _isClose;                                 /* +14 */
    bool _isCtrl;                                  /* +15 */
    bool _isCutConnect;                            /* +16 */
    char _pad17[3];
    int _utilReturn;                               /* +20 */
    int _utilNext;                                 /* +24 */
    bool _isHaveSaveData;                          /* +28 */
    char _pad29[3];
    beNDMWLoadSlotPlayer *_haveSaveData;           /* +32 */
    int _sysStat0;                                 /* +36 */
    int _sysStat1;                                 /* +40 */
    int _sysStat2;                                 /* +44 */
    int _sysStat3;                                 /* +48 */
    IG_OBJECT_DEFINE(beNDMWLoadSavePlWork)
    inline bool getIsEntry() const { return _isEntry; }
    inline void setIsEntry(bool isEntry) { _isEntry = isEntry; }
    inline bool getIsRdy() const { return _isRdy; }
    inline void setIsRdy(bool isRdy) { _isRdy = isRdy; }
    inline void setIsClose(bool isClose) { _isClose = isClose; }
    inline bool getIsCtrl() const { return _isCtrl; }
    inline void setIsCtrl(bool isCtrl) { _isCtrl = isCtrl; }
    inline bool getIsCutConnect() const { return _isCutConnect; }
    inline int getUtilReturn() const { return _utilReturn; }
    inline int getSysStat0() const { return _sysStat0; }
    inline int getSysStat1() const { return _sysStat1; }
    inline int getSysStat2() const { return _sysStat2; }
private:
    static igMetaField *k_isEntry;
public:
    static igMetaField *k_isRdy;
    static igMetaField *k_isClose;
    static igMetaField *k_isCtrl;
    static igMetaField *k_isCutConnect;
    static igMetaField *k_utilReturn;
    static igMetaField *k_utilNext;
    static igMetaField *k_isHaveSaveData;
    static igMetaField *k_haveSaveData;
    static igMetaField *k_sysStat0;
    static igMetaField *k_sysStat1;
    static igMetaField *k_sysStat2;
    static igMetaField *k_sysStat3;
    static igMetaField *k_sysCount0;
};
}
}

#endif
