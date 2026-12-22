#ifndef DW4_GAME_NDMW_BENDMWLOGO_H
#define DW4_GAME_NDMW_BENDMWLOGO_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWMcUtilCtrl.h"

namespace Gap {
namespace Bec {
/* The first screen: tests the memory cards, says what is wrong with them, then shows the logos. 92 bytes. */
class beNDMWLogo : public beBaseInfoManager {
public:
    enum Message { RUN };
    beSystem *_system_;                            /* +32 */
    bePadManager *_padManager;                     /* +36 */
    igSmartPointer<beNDMWMcUtilCtrl> _mcUtilCtrl;  /* +40 */
    int _connect;                                  /* +44 */
    bool _reCheck;                                 /* +48 */
    char _pad49[3];
    int _retryCount;                               /* +52 */
    bool _isUseSave;                               /* +56 */
    bool _isMtap;                                  /* +57 */
    char _pad58[2];
    int _select;                                   /* +60 */
    int _errTarget;                                /* +64 */
    int _errType;                                  /* +68 */
    int _cardResult[5];                            /* +72 */
    IG_OBJECT_DEFINE(beNDMWLogo)
    static igMetaField *k_padManager;
    static igMetaField *k_system;
    static igMetaField *k_mcUtilCtrl;
    static igMetaField *k_connect;
    static igMetaField *k_reCheck;
    static igMetaField *k_retryCount;
    static igMetaField *k_isUseSave;
    static igMetaField *k_isMtap;
    static igMetaField *k_select;
    static igMetaField *k_errTarget;
    static igMetaField *k_errType;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    void runMessageScript(int callNo);
    void clearMessageText();
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
