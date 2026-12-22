#include "dw4/game/beDataBase.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlEnemy.h"
#include "dw4/game/ndmw/beNDMWMdlEnemyInfoWork.h"
#include "dw4/game/beBaseInfoDataList.h"
#include <string.h>

/* Delay before the rare icon request is delivered. */
#define RARE_ICON_DELAY 60

namespace Gap {
namespace Bec {

/* beNDMWMdlEnemy: the model controller of an enemy Digimon. It answers KIND_ENEMY, registers as an
 * ENEMY receiver, and on GENERATE creates the enemy's info work from the message (database record
 * and HP), asks the enemy database for the record's RARITY and, when it is set, sends SETRAREICON
 * back to the enemy's own info after a delay of 60. */

bool beNDMWMdlEnemy::isKind(const char *kind)
{
    return strcmp(kind, "KIND_ENEMY") == 0;
}

void beNDMWMdlEnemy::registerReceiver(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "ENEMY");
}

void beNDMWMdlEnemy::onGenerate(beBaseInfoRam *ram)
{
    beBaseInfo *info = ram->_parentInfo;
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beNDMWMdlEnemyInfoWork> work = beNDMWMdlEnemyInfoWork::_instantiateRefFromPool(userPool(this));
        data->_work = work.p;
        if (_messenger->getIntCount() != 0) {
            work.p->_recNo = _messenger->getInt(0);
            work.p->_mHp.p->_data = _messenger->getInt(1);
            work.p->_hp.p->_data = _messenger->getInt(1);
            _messenger->pushArgContext();
            _messenger->sendNamed("DATABASE", "enemy", 0, "GETDATABASE");
            int rarity = ((beDataBase *)_messenger->getObject(0))->getRecordInt(work->_recNo, "RARITY");
            if (rarity != 0) {
                int ramNo = ram->_ramNo;
                _messenger->prepareDelayedSelection("ENEMY", info->getName(), ramNo);
                _messenger->appendInt(rarity);
                _messenger->enqueueSelected("SETRAREICON", RARE_ICON_DELAY);
            }
            _messenger->popArgContext();
        }
    }
    generate(ram);
}

void beNDMWMdlEnemy::onSequenceChange(beBaseInfoRam *ram)
{
    checkStatusSequence(ram);
}
}
}
