#include "dw4/game/beDataObjFloatList.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjString.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer2.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer2InfoWork.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include <stdio.h>
#include <string.h>

namespace Gap {
namespace Bec {

/* The frames a chip has to run before it can raise its player. */
enum { CHIP_START_FRAMES = 10 };
/* A chip switches on for a player within thirty units, squared. */
#define CHIP_DISTANCE_SQUARED 900.0f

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
 * matching construct: natural, positions->_data->set(ramNo * 3 + axis, position[axis]): 10 words differ */
static inline void storeCoordinate(beDataObjFloatList *record, const igVec3f &position, int row, int axis)
{
    const float *value = &position.vec[axis];
    igFloatList *list = record->_data.p;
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
        igSmartPointer<beNDMWMdlPlayer2InfoWork> work(beNDMWMdlPlayer2InfoWork::_instantiateRefFromPool(userPool(this)));
        data->_work = work.p;
    }
    generate(ram);
    _messenger->sendGroup("GAMERAM", "GETCOMMON");
    beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
    beDataObjStringList *stages = common->searchStringList("BKCHIPSTAGE");
    beDataObjFloatList *positions = common->searchFloatList("BKCHIPPOS");
    const char *stageName = _system->_stageName.p;
    int ramNo = ram->getRamNo();
    stages->getData()->set(ramNo, igStringRef(stageName));
    data->_node->_m.getTranslation(position);
    storeCoordinate(positions, position, ramNo, 0);
    storeCoordinate(positions, position, ramNo, 1);
    storeCoordinate(positions, position, ramNo, 2);
}

/* Each frame: counts the first ten frames, after which RAISE may use the chip, and switches the chip on when the nearest
 * player comes near it and off when that player leaves. With no player to be found its end script runs instead. */
void beNDMWMdlPlayer2::updateControl(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beNDMWMdlPlayer2InfoWork *work = (beNDMWMdlPlayer2InfoWork *)data->_work.p;
    if (work->_timerCount < CHIP_START_FRAMES) {
        work->_timerCount++;
    }
    _padManager->getPadForPlayer(ram->_ramNo);  /* the original asks for the pad and does not use it */
    if (beTargetObj::selectTarget(data->_node->_m, "PLAYER", "NEAR")) {
        float distanceSq = beTargetObj::getTargetDistanceSq();
        if (!work->_isPowerOn) {
            if (distanceSq < CHIP_DISTANCE_SQUARED) {
                work->_isPowerOn = true;
                onMessageText(ram, "SQ_SWON");
            }
        } else if (!(distanceSq <= CHIP_DISTANCE_SQUARED)) {
            work->_isPowerOn = false;
            onMessageText(ram, "SQ_SWOF");
        }
    } else {
        _luaManager->runNamedChunk("end_g_000bcaps.lua", 0);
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
        beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
        igStringRefList *stages = common->searchStringList("BKCHIPSTAGE")->getData();
        igFloatList *positions = common->searchFloatList("BKCHIPPOS")->_data;
        int ramNo = ram->getRamNo();
        if (stages->get(ramNo) != 0 && strcmp(_system->_stageName, stages->get(ramNo)) == 0) {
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
        if (work->_timerCount < CHIP_START_FRAMES)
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
        beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
        if (!running) {
            player->searchInt("HP")->_data = hp;
            const char *digimon = player->searchString("DIGIMONNAME")->_data;
            if (*digimon == 0) digimon = "p_agumon";
            _messenger->selectReceivers("MODELCTRL", digimon, ram->_ramNo);
            _messenger->appendMatrix(matrix);
            _messenger->appendString("SQ_CMBK");
            _messenger->dispatchSelected("GENERATE");
        }
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
        int bitIndex = ram->_ramNo * 2;
        int bit = common->searchIntList("BKCHIPDATA")->_data->get(bitIndex);
        bit += player->searchInt("BIT")->_data;
        player->searchInt("BIT")->_data = bit;
        common->searchIntList("BKCHIPDATA")->_data->set(bitIndex, 0);
        const char *digimon = player->searchString("DIGIMONNAME")->_data;
        const char *chipName = common->searchStringList("BKCHIPNAME")->getData()->get(ram->getRamNo());
        if (strcmp(digimon, chipName) == 0) {
            int expIndex = ram->_ramNo * 2 + 1;
            int chipExp = common->searchIntList("BKCHIPDATA")->_data->get(expIndex);
            int exp = chipExp * percent / 100;
            exp += player->searchInt("EXP")->_data;
            player->searchInt("EXP")->_data = exp;
            common->searchIntList("BKCHIPDATA")->_data->set(expIndex, 0);
        }
        _messenger->sendDelayedNamed("PLAYER2", 0, ram->_ramNo, "SQ_EXIT", 0);
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        common = (beDataObjList *)_messenger->getObject(0);
        common->searchStringList("BKCHIPSTAGE")->getData()->set(ram->_ramNo, igStringRef());
        return true;
    }
    return false;
}
}
}
