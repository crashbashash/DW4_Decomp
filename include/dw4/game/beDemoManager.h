#ifndef DW4_GAME_BEDEMOMANAGER_H
#define DW4_GAME_BEDEMOMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDemoManagerWork.h"
#include "dw4/game/beDemoManagerWorkList.h"

/* What a demo-manager keep-message does when the demo plays (beDemoKeepMes._kind). */
enum DemoKeepMesKind {
    DEMO_MES_SEND,             /* send the message, now or after _sendTime */
    DEMO_MES_SEND_UNTIL_TRUE,  /* send it again every update until the bool reply is true */
    DEMO_MES_SEND_UNTIL_FALSE, /* send it again every update until the bool reply is false */
    DEMO_MES_SWITCH,           /* send it and jump to the case matching the int reply */
    DEMO_MES_CASE,             /* a switch branch labelled _ramNo; reached in order, it skips to the end */
    DEMO_MES_SWITCH_END,       /* closes a switch */
    DEMO_MES_MSGBOX,           /* message box text; playing does nothing with it */
    DEMO_MES_LUA               /* run the Lua chunk named by _mesParam */
};

namespace Gap {
namespace Bec {
/* Plays scenes: a script writes down messages in order (`DM...`), and they are sent one after the other, with
 * waits between. 36 bytes. */
class beDemoManager : public igInfoManager {
public:
    beMessenger *_messenger;                       /* +16 */
    beLua *_lua;                                   /* +20 */
    igSmartPointer<beDemoManagerWork> _buildData;  /* +24 */
    igSmartPointer<beDemoManagerWorkList> _activeDataList; /* +28 */
    bool _turningOK;                               /* +32 */
    bool _disableRemoveAll;                        /* +33 */
    bool _calledRemoveAll;                         /* +34 */
    char _pad35[1];
    IG_OBJECT_DEFINE(beDemoManager)
    static igMetaField *k_messenger;
    static igMetaField *k_lua;
    static igMetaField *k_buildData;
    static igMetaField *k_activeDataList;
    static igMetaField *k_turningOK;
    static igMetaField *k_disableRemoveAll;
    static igMetaField *k_calledRemoveAll;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    void Case(int ramNo);
    void addKeepMes(int kind, const char *group, const char *infoName, int ramNo, const char *message, const char *param, long long sendTime);
    void msgBox(const char *text, int ramNo);
    void run();
    void setLua(const char *chunk);
    void switchEnd();
    void switchSD(const char *group, const char *infoName, int ramNo, const char *message, const char *param);
};
}
}

#endif
