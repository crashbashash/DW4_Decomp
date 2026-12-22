#include "dw4/support/reflected.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/maths/igMatrix44f.h"
#include <stdio.h>
#include <string.h>

namespace Gap {
namespace Bec {

/* The strings of a record.
 * matching construct: through this accessor; the field itself moves two registers */
static inline igStringRefList *dataOf(const ::beDataObjStringList *record) { return (igStringRefList *)record->_data; }

/* beNDMWMdlPlayer2: a player's backup chip, left where the player fell. It switches on when a player comes near, runs
 * its script while none is there, and RAISE brings the player back with the BIT and EXP it kept. */
void beNDMWMdlPlayer2::begin()
{
    beBaseInfoManager::begin();
    _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
}

bool beNDMWMdlPlayer2::isKind(const char *kind)
{
    return strcmp(kind, "KIND_PLAYER2") == 0;
}

void beNDMWMdlPlayer2::registerReceiver(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "PLAYER2");
}

/* Stores one coordinate of a chip in the list all chips share, three to each.
 * matching construct: igTDataList::set written out; retail works the place out after the test of the count */
static inline void storeCoordinate(::beDataObjFloatList *record, const igVec3f &position, int row, int axis)
{
    const float *value = &position.vec[axis];
    igFloatList *list = (igFloatList *)record->_data;
    const int count = list->_count;
    if (count != 0) {
        const int place = row * 3 + axis;
        if (place >= 0 && place < count) {
            float *coordinates = (float *)list->_data;
            coordinates[row * 3 + axis] = *value;
        }
    }
}

/* Notes the stage and the place of the chip in the common record. */
void beNDMWMdlPlayer2::onGenerate(beBaseInfoRam *ram)
{
    igVec3f position;
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beNDMWMdlPlayer2InfoWork> work(beNDMWMdlPlayer2InfoWork::_instantiateFromPool(userPool(this)));
        data->_work = work.p;
    }
    generate(ram);
    _messenger->sendGroup("GAMERAM", "GETCOMMON");
    ::igObject *common = (::igObject *)_messenger->getObject(0);
    ::beDataObjStringList *stages = igProperty_GetRecordStringList(common, "BKCHIPSTAGE");
    ::beDataObjFloatList *positions = igProperty_GetRecordFloatList(common, "BKCHIPPOS");
    const char *stageName = (const char *)_system->_stageName;
    int ramNo = ram->getRamNo();
    dataOf(stages)->set(ramNo, igStringRef(stageName));
    igMatrix44f_GetTranslation(data->_node->_m.m, position.vec);
    storeCoordinate(positions, position, ramNo, 0);
    storeCoordinate(positions, position, ramNo, 1);
    storeCoordinate(positions, position, ramNo, 2);
}

void beNDMWMdlPlayer2::updateControl(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beNDMWMdlPlayer2InfoWork *work = (beNDMWMdlPlayer2InfoWork *)data->_work.p;
    if (work->_timerCount < 10) {
        work->_timerCount++;
    }
    _padManager->getPadForPlayer(ram->_ramNo);
    if (beTargetObj::selectTarget(data->_node->_m.m, "PLAYER", "NEAR")) {
        float distance = beTargetObj::getTargetDistanceSq();
        if (!work->_isPowerOn) {
            if (distance < 900.0f) {
                work->_isPowerOn = true;
                onMessageText(ram, "SQ_SWON");
            }
        } else if (!(distance <= 900.0f)) {
            work->_isPowerOn = false;
            onMessageText(ram, "SQ_SWOF");
        }
    } else {
        beLua__RunNamedChunk(_luaManager, "end_g_000bcaps.lua", 0);
    }
}

/* GENESTAGE puts the chip back when its stage is entered again; RAISE brings the player back, once the chip has run
 * for ten frames. */
bool beNDMWMdlPlayer2::onPreMessage(beBaseInfoRam *ram, const char *message)
{
    if (strcmp(message, "GENERATE") == 0) {
        if (ram->_isRun)
            onMessageText(ram, "REMOVE");
    } else if (strcmp(message, "GENESTAGE") == 0) {
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        ::igObject *common = (::igObject *)_messenger->getObject(0);
        igStringRefList *stages = dataOf(igProperty_GetRecordStringList(common, "BKCHIPSTAGE"));
        igFloatList *positions = (igFloatList *)igProperty_GetRecordFloatList(common, "BKCHIPPOS")->_data;
        int ramNo = ram->getRamNo();
        if (stages->get(ramNo) != 0 && strcmp((const char *)_system->_stageName, stages->get(ramNo)) == 0) {
            float x = positions->get(ramNo * 3);
            float y = positions->get(ramNo * 3 + 1);
            float z = positions->get(ramNo * 3 + 2);
            char sequence[16];
            _messenger->prepareDelayedSelection("MODELCTRL", "g_000bcaps", ram->_ramNo);
            _messenger->appendVec3(igVec3f(x, y, z));
            sprintf(sequence, "SQ_ENTR%dP", ram->_ramNo + 1);
            _messenger->appendString(sequence);
            _messenger->enqueueSelected("GENERATE", 1);
        }
        return true;
    } else if (strcmp(message, "RAISE") == 0) {
        beNDMWMdlPlayer2InfoWork *work = (beNDMWMdlPlayer2InfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
        if (work->_timerCount < 10)
            return true;
        igMatrix44f matrix = _messenger->getMatrix(0);
        int percent = _messenger->getInt(0);
        int hp = _messenger->getInt(1);
        bool running = false;
        _messenger->sendNamed("PLAYER", 0, ram->_ramNo, "ISRUN");
        int count = _messenger->getBoolCount();
        for (int i = 0; i < count; i++) {
            if (_messenger->getBool(i) == 1) {
                running = true;
                break;
            }
        }
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("GETPLAYER");
        ::igObject *player = (::igObject *)_messenger->getObject(0);
        if (!running) {
            igProperty_GetRecord(player, "HP")->_data = hp;
            const char *digimon = (const char *)igProperty_GetRecordString(player, "DIGIMONNAME")->_data;
            if (*digimon == 0) digimon = "p_agumon";
            _messenger->selectReceivers("MODELCTRL", digimon, ram->_ramNo);
            _messenger->appendMatrix(matrix);
            _messenger->appendString("SQ_CMBK");
            _messenger->dispatchSelected("GENERATE");
        }
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        ::igObject *common = (::igObject *)_messenger->getObject(0);
        int bitIndex = ram->_ramNo * 2;
        int bit = ((igIntList *)igProperty_GetRecordIntList(common, "BKCHIPDATA")->_data)->get(bitIndex);
        bit += igProperty_GetRecord(player, "BIT")->_data;
        igProperty_GetRecord(player, "BIT")->_data = bit;
        ((igIntList *)igProperty_GetRecordIntList(common, "BKCHIPDATA")->_data)->set(bitIndex, 0);
        const char *digimon = (const char *)igProperty_GetRecordString(player, "DIGIMONNAME")->_data;
        const char *chipName = dataOf(igProperty_GetRecordStringList(common, "BKCHIPNAME"))->get(ram->getRamNo());
        if (strcmp(digimon, chipName) == 0) {
            int expIndex = ram->_ramNo * 2 + 1;
            int chipExp = ((igIntList *)igProperty_GetRecordIntList(common, "BKCHIPDATA")->_data)->get(expIndex);
            int exp = (chipExp * percent) / 100;
            exp += igProperty_GetRecord(player, "EXP")->_data;
            igProperty_GetRecord(player, "EXP")->_data = exp;
            ((igIntList *)igProperty_GetRecordIntList(common, "BKCHIPDATA")->_data)->set(expIndex, 0);
        }
        _messenger->sendDelayedNamed("PLAYER2", 0, ram->_ramNo, "SQ_EXIT", 0);
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        common = (::igObject *)_messenger->getObject(0);
        dataOf(igProperty_GetRecordStringList(common, "BKCHIPSTAGE"))->set(ram->_ramNo, igStringRef());
        return true;
    }
    return false;
}
}
}
