#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2COMMDLCTRL_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2COMMDLCTRL_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beLoadIntf2ComMdlDataList.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* Starts and closes the models of the load screens, and knows which are still opening or closing. 40 bytes. */
class beNDMWLoadIntf2ComMdlCtrl : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    igSmartPointer<beLoadIntf2ComMdlDataList> _openDataList; /* +20 */
    igSmartPointer<beLoadIntf2ComMdlDataList> _closeDataList; /* +24 */
    igVec3f _pos;                                  /* +28 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2ComMdlCtrl)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_openDataList;
    static igMetaField *k_closeDataList;
    static igMetaField *k_pos;
    void start(int ramNo, const char *infoName, const char *openSQ, bool recordOpen);
    void startAt(int ramNo, const char *infoName, const char *openSQ, igVec3f position, bool recordOpen);
    void play(int ramNo, const char *infoName, const char *openSQ, bool recordOpen);
    bool isSequence(int ramNo, const char *infoName, const char *sqName);
    bool isOpenQueueEmpty();
    void close(int ramNo, const char *infoName, const char *openSequence, bool trackClose);
    bool isRunning(int slot, const char *name);
    bool isCloseQueueEmpty();
    void poll();
};
}
}

#endif
