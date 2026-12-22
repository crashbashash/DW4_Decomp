#ifndef DW4_GAME_NDMW_BENDMWMDLPEBASE_H
#define DW4_GAME_NDMW_BENDMWMDLPEBASE_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* What players and enemies have in common: poison, sleep and the other states, with their icons. 44 bytes. */
class beNDMWMdlPEBase : public beModelCtrl {
public:
    enum DamageSeq { SQ_SDMG, SQ_MDMG, SQ_LDMG, SQ_DDMG, SQ_DEAD, SQ_SDMGC, SQ_SDMGF, SQ_SDMGI, SQ_SDMGT, SQ_SDMGD };
    enum StatusName { POISON, ATTACKDOWN, POWERDOWN, BIND, REFRACT, SPEEDUP, POWERUP, METAL, SLEEP, STUN, RARE };
    enum MsgAction { SETPOISON, SETSLEEP, SETSTUN, SETBIND, SETATTACKDOWN, SETPOWERDOWN, SETRAREICON, SETSPEEDUP, SETPOWERUP, SETREFRACT, SETMETAL, CLEARMETAL, CHECKSTATUS, CLEARSTATUS, ALLCLEARSTATUS, GETPEBASEWORK };
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWMdlPEBase)
    virtual void onUpdateRam(beBaseInfoRam *ram);
    virtual bool onPreMessage(beBaseInfoRam *ram, const char *message);
private:
    int showStatusIcon(beBaseInfoRam *ram, const char *iconName, int iconRamNo, int slot, bool restart);
public:
    void loadDownData(beBaseInfoRam *ram, beNDMWMdlPEBaseInfoWork *work);
    void loadUpData(beBaseInfoRam *ram, beNDMWMdlPEBaseInfoWork *work);
    void recalcPlayer(beBaseInfoRam *ram, beNDMWMdlPEBaseInfoWork *work);
protected:
    void checkStatusSequence(beBaseInfoRam *ram);
public:
    static igMetaEnum *getDamageSeqMetaEnum();
private:
    static igMetaEnum *DamageSeq_Meta;
public:
    static igMetaEnum *getStatusNameMetaEnum();
private:
    static igMetaEnum *StatusName_Meta;
public:
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
