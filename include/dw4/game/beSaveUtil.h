#ifndef DW4_GAME_BESAVEUTIL_H
#define DW4_GAME_BESAVEUTIL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveApi.h"
#include "dw4/game/beSvConnectCheck.h"

namespace Gap {
namespace Bec {
/* Does the jobs on the memory cards, one at a time, while a screen that needs them is open. 40 bytes. */
class beSaveUtil : public beBaseInfoManager {
public:
    /* beBaseInfoRam::_st2 of a session, whether a request runs, and _st1 while the session is on. The names are the original's,
     * from the GameCube program. */
    enum UTIL_STAT2 { WAIT, ACTIVE };
    enum UTIL_STAT1 { INIT_UTIL, MOVE_UTIL, END_UTIL };
    enum Message { GENERATE, REMOVE, REQUEST_FILEMAKE, REQUEST_FILEFIND, REQUEST_FORMAT, REQUEST_USE_CHECK, REQUEST_READ_MEDIA, REQUEST_WRITE_MEDIA, REQUEST_GETFREESIZE, GETDELIVER, REPORT, ISBUSY, GETRESULT, ISRDY, CHECKMEM, GETOPERATE, ISUSESAVEPOINT, XBOX_HD_CAPACHK };
    igSmartPointer<beSaveApi> _api;                /* +32 */
    igSmartPointer<beSvConnectCheck> _connectCheck; /* +36 */
    IG_OBJECT_DEFINE(beSaveUtil)
    static igMetaField *k_api;
    static igMetaField *k_connectCheck;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    bool startApi(beSaveUtilInfoRam *info, beSaveApi *request);
    void pollConnectCheck(beSaveUtilInfoRam *info);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
