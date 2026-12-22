#ifndef DW4_BENDMWGAMERAM_H
#define DW4_BENDMWGAMERAM_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/support/reflected.h"

extern "C" {
igMetaEnum *FightCom_GetMetaEnum(void);
igMetaEnum *GameRamMessage_GetMetaEnum(void);
void beNDMWGameRam_igObjectList_Remove(void *list, int index);
}

/* The database tables, asked for the first time they are needed. */
namespace Gap {
namespace Bec {

inline beDataBase *beNDMWGameRam::getDBShinka()
{
    if (_dBShinka == 0) {
        _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
        _dBShinka = (beDataBase *)_messenger->getObject(0);
    }
    return _dBShinka;
}

inline beDataBase *beNDMWGameRam::getDBPcTech()
{
    if (_dBPcTech == 0) {
        _messenger->sendNamed("DATABASE", "pcTech", 0, "GETDATABASE");
        _dBPcTech = (beDataBase *)_messenger->getObject(0);
    }
    return _dBPcTech;
}

inline beDataBase *beNDMWGameRam::getDBEnemy()
{
    if (_dBEnemy == 0) {
        _messenger->sendNamed("DATABASE", "enemy", 0, "GETDATABASE");
        _dBEnemy = (beDataBase *)_messenger->getObject(0);
    }
    return _dBEnemy;
}

inline beDataBase *beNDMWGameRam::getDBEneatk()
{
    if (_dBEneatk == 0) {
        _messenger->sendNamed("DATABASE", "eneatk", 0, "GETDATABASE");
        _dBEneatk = (beDataBase *)_messenger->getObject(0);
    }
    return _dBEneatk;
}

}
}

#endif
