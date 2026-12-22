#ifndef DW4_GAME_NDMW_BENDMWMCUTILCTRL_H
#define DW4_GAME_NDMW_BENDMWMCUTILCTRL_H

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveDataDeliver.h"
#include "dw4/game/ndmw/beNDMWMcSlotList.h"

namespace Gap {
namespace Bec {
/* Asks for the jobs on the memory cards that a screen needs, for one player at a time. 64 bytes. */
class beNDMWMcUtilCtrl : public igObject {
public:
    beMessenger *_messenger;                       /* +8 */
    bool _isUseUtil;                               /* +12 */
    bool _isRdy;                                   /* +13 */
    bool _isRun;                                   /* +14 */
    bool _isMtap;                                  /* +15 */
    bool _isFormatRun;                             /* +16 */
    char _pad17[3];
    int _tgCon;                                    /* +20 */
    int _usePlNo;                                  /* +24 */
    int _kind;                                     /* +28 */
    int _result;                                   /* +32 */
    bool _isResult;                                /* +36 */
    char _pad37[3];
    igSmartPointer<beSaveDataDeliver> _svData;     /* +40 */
    igSmartPointer<beNDMWMcSlotList> _slot;        /* +44 */
    int _st0;                                      /* +48 */
    int _st1;                                      /* +52 */
    int _st2;                                      /* +56 */
    int _st3;                                      /* +60 */
    IG_OBJECT_DEFINE(beNDMWMcUtilCtrl)
    inline bool getIsUseUtil() const { return _isUseUtil; }
    inline int getResult() const { return _result; }
private:
    static igMetaField *k_messenger;
public:
    static igMetaField *k_isUseUtil;
    static igMetaField *k_isRdy;
    static igMetaField *k_isRun;
    static igMetaField *k_isMtap;
    static igMetaField *k_isFormatRun;
    static igMetaField *k_tgCon;
    static igMetaField *k_usePlNo;
    static igMetaField *k_kind;
    static igMetaField *k_result;
    static igMetaField *k_isResult;
    static igMetaField *k_svData;
    static igMetaField *k_slot;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    inline virtual void userInstantiate(bool fromPersistentObject) {
        igObject::userInstantiate(fromPersistentObject);
        getMeta()->getInstanceCount(true);
        _svData->allocateData(0x8000);
    }
    inline virtual void userRelease() { _svData->freeData(); getMeta()->getInstanceCount(true); igObject::userRelease(); }
    void init(beMessenger *messenger, int kindHard);
    void generate();
    bool checkReady();
    void remove();
    bool isRemoved();
    void request(int kind, int slot);
    void update();
};
}
}

#endif
