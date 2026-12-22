#include "dw4/game/beDataBase.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"

/* The sixteen species a player can digivolve into, in the order of the BASE_* arrays. */
enum { FORM_DORUMON = 3, FORM_COUNT = 16 };
/* Weapon-type skill levels stored per form in BASE_SKILL: blunt, slash, stab, bash, shot, crush,
 * blast, heal, force. */
enum { SKILL_COUNT = 9 };
/* The int list of a player's data-list record `name`. */
static inline igIntList *playerIntList(beNDMWGameRam *gameRam, int playerNo, const char *name) {
    return ((beDataObjList *)(((igObject **)((igObjectList *)gameRam->_playerDataListList)->_data)[playerNo]))->searchIntList(name)->_data;
}

namespace Gap {
namespace Bec {

/* beNDMWShinkaCtrl: the forms a player has digivolved into, with the values the player has as each. */
void beNDMWShinkaCtrl::setup(igInsightCore *insight, int playerNo)
{
    _playerNo = playerNo;
    _messenger = (beMessenger *)insight->getManagerByType(beMessenger::getClassMeta());
    _gameRam = (beNDMWGameRam *)insight->getManagerByType(beNDMWGameRam::getClassMeta());
    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
    _dBShinka = (beDataBase *)_messenger->getObject(0);
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    _playerParameter = (beDataObjList *)_messenger->getObject(0);
    buildFormList();
}

/* Lists the forms the player may use, Dorumon first. */
void beNDMWShinkaCtrl::buildFormList()
{
    _list->removeAll();
    igBoolList *isUse = _playerParameter->searchBoolList("BASE_ISUSE")->_data;
    _playerParameter->searchIntList("BASE_LEVEL");
    for (int form = 0; form < FORM_COUNT; form++) {
        if (isUse->get(form) != 0) {
            igSmartPointer<beNDMWShinkaObject> entry = beNDMWShinkaObject::_instantiateRefFromPool(userPool(this));
            entry->load(_gameRam, _playerNo, form);
            if (form == FORM_DORUMON) {
                /* matching construct: insert(0, entry) loads the list after the word is stored (words 120 and 122); the word
                 * stands in an array of one here and is read back through its address */
                igObject *retained;
                igObject *inserted[1];
                igObjectList *list = _list;
                retained = (igObject *)inserted;
                inserted[0] = entry;
                retained = *(igObject **)retained;
                igObject::ref(retained);
                ((Gap::Core::igTDataList<igObject *> *)list)->insert(0, 1, inserted);
            } else {
                _list->append(entry);
            }
        }
    }
}

/* Reads the player's values as this form. */
void beNDMWShinkaObject::load(beNDMWGameRam *gameRam, int playerNo, int form)
{
    _id = form;
    setName(gameRam->getDBShinka()->getRecordString(form, "NAME"));
    _level = playerIntList(gameRam, playerNo, "BASE_LEVEL")->get(form);
    _hpMax = gameRam->calcMaxPoints(playerNo, form, 1);
    _mpMax = gameRam->calcMaxPoints(playerNo, form, 0);
    _tsuyosa = gameRam->calcAttribute(playerNo, form, 0);
    _mamori = gameRam->calcAttribute(playerNo, form, 1);
    _kashikosa = gameRam->calcAttribute(playerNo, form, 2);
    _seishin = gameRam->calcAttribute(playerNo, form, 3);
    _subayasa = gameRam->calcAttribute(playerNo, form, 4);
    igIntList *skills = playerIntList(gameRam, playerNo, "BASE_SKILL");
    _blunt = skills->get(form * SKILL_COUNT + 0);
    _slash = skills->get(form * SKILL_COUNT + 1);
    _stab = skills->get(form * SKILL_COUNT + 2);
    _bash = skills->get(form * SKILL_COUNT + 3);
    _shot = skills->get(form * SKILL_COUNT + 4);
    _crush = skills->get(form * SKILL_COUNT + 5);
    _blast = skills->get(form * SKILL_COUNT + 6);
    _heal = skills->get(form * SKILL_COUNT + 7);
    _force = skills->get(form * SKILL_COUNT + 8);
}
}
}
