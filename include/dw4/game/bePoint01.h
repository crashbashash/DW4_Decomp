#ifndef DW4_GAME_BEPOINT01_H
#define DW4_GAME_BEPOINT01_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The points of a stage where players can appear. Whoever changes the stage chooses the point. 36 bytes. */
class bePoint01 : public beBaseInfoManager {
public:
    enum MsgAction { SHOWPOLYGON, HIDEPOLYGON, GETMATRIX, GETMATRIXDIRECT, GETPOINTNAME, SETGENERATEPOS, GETGENERATEPOS };
    int _pointNo;                                  /* +32 */
    IG_OBJECT_DEFINE(bePoint01)
    static igMetaField *k_pointNo;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
private:
    void getMatrix(bePoint01Info *info, int pointIndex, int childIndex);
public:
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
