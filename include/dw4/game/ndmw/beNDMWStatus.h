#ifndef DW4_GAME_NDMW_BENDMWSTATUS_H
#define DW4_GAME_NDMW_BENDMWSTATUS_H

#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Opens the status screen and the shops, freezes the stage meanwhile, and shows the values of a player. 44 bytes. */
class beNDMWStatus : public beBaseInfoManager {
public:
    enum Message { GENERATE, REMOVE, UPDATE, GETSHOPDATA, ONPREVIEW, OFPREVIEW, ISRUN };
    enum SubWnd { STATUS, XDATA, LABO, BANK, CNOS, DISK, WPU, APU, CHIP, JUNK, CARD };
    igSmartPointer<beNDMWWindow> _windowPro;       /* +32 */
    int _whoGenerate;                              /* +36 */
    int _subWndNo;                                 /* +40 */
    IG_OBJECT_DEFINE(beNDMWStatus)
    static igMetaField *k_windowPro;
    static igMetaField *k_whoGenerate;
    static igMetaField *k_subWndNo;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
private:
    void prepareWork(beNDMWStatusInfoRam *ram);
public:
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
public:
    static igMetaEnum *getSubWndMetaEnum();
private:
    static igMetaEnum *SubWnd_Meta;
    void setCellText(const char *field, const char *cell, const char *text);
    void restoreParameter(const char *cell, int value, char *text);
    void showValue(beDataObjList *player, const char *record, const char *cell, char *text);
    void showParameter(beDataObjList *player, const char *record, const char *cell, char *text, beNDMWStatusInfoWork *work);
    void previewParameter(beDataObjList *player, const char *record, const char *cell, beNDMWStatusInfoWork *work, int index, char *text);
};
}
}

namespace Gap {
namespace Bec {
/* The service that reads the items' records and works out what equipment does. */
static inline beNDMWStatus *statusOf(const beNDMWWindow *window) {
    return (beNDMWStatus *)window->_insight->getManagerByType(beNDMWStatus::getClassMeta());
}
}
}

#endif
