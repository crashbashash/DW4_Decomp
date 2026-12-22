#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlMapCursor.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/stateSteps.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* A player's cursor on the map screen: opens when the player is there, closes when not, and follows the map. */
bool beNDMWMdlMapCursor::isKind(const char *kind)
{
    return strcmp(kind, "KIND_MAPCURSOR") == 0;
}

/* GENERATE makes the model's work. The message may name the model that the hits of this one are credited to, by its name
 * and number. */
void beNDMWMdlMapCursor::onGenerate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beModelCtrlInfoWork> work(beModelCtrlInfoWork::_instantiateRefFromPool(userPool(this)));
        data->_work = work.p;
        if (_messenger->getIntCount() != 0) {
            work->setHitParentName(_messenger->getString(0));
            work.p->_hitParentRamNo = _messenger->getInt(0);
        }
    }
    generate(ram);
}

void beNDMWMdlMapCursor::onUpdateRam(beBaseInfoRam *ram)
{
    static const char *openSequences[] = { "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03" };
    bool hasPlayer = false;
    igVec3f position = g_vec3Zero;
    bool isShown = false;
    _messenger->sendRam("PLAYER", ram->_ramNo, "GETMATRIX");
    if (_messenger->getMatrixCount() != 0) {
        igMatrix44f playerMatrix = _messenger->getMatrix(0);
        playerMatrix.getTranslation(position);
        hasPlayer = true;
    }
    switch (ram->_st0) {
    case 0:
        if (hasPlayer) {
            int ramNo = ram->_ramNo;
            _messenger->sendNamed("MODELCTRL", ram->_parentInfo->getName(), ramNo, openSequences[ramNo]);
            isShown = true;
            setState(ram, 1);
        }
        break;
    case 1:
        if (hasPlayer == false) {
            int ramNo = ram->_ramNo;
            _messenger->sendNamed("MODELCTRL", ram->_parentInfo->getName(), ramNo, "SQ_CLOSE");
            setState(ram, 0);
        }
        isShown = true;
        break;
    }
    if (isShown) {
        _messenger->sendGroup("MAPBASE", "GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            igVec3f mapPosition;
            igMatrix44f mapMatrix = _messenger->getMatrix(0);
            mapMatrix.getTranslation(mapPosition);
            position += mapPosition;
            beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
            position[1] = 0.0f;
            data->_node->_m.setTranslation(position);
        }
    }
}
}
}
