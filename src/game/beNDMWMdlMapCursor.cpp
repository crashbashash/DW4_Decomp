#include "dw4/game/beMessenger.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* A player's cursor on the map screen: opens when the player is there, closes when not, and follows the map. */
bool beNDMWMdlMapCursor::isKind(const char *kind)
{
    return strcmp(kind, "KIND_MAPCURSOR") == 0;
}

void beNDMWMdlMapCursor::onGenerate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beModelCtrlInfoWork> work(beModelCtrlInfoWork::_instantiateFromPool(userPool(this)));
        data->_work = work.p;
        if (_messenger->getIntCount() != 0) {
            /* matching construct: setHitParentName written out; its inline keeps the work and the new string in each
             * other's registers */
            const char *name = _messenger->getString(0);
            char *interned;
            beModelCtrlInfoWork *made = work.p;
            interned = StringPool_Intern(InternedStrings::get(), name);
            releaseString(made->_hitParentName.p);
            made->_hitParentName.p = interned;
            work.p->_hitParentRamNo = _messenger->getInt(0);
        }
    }
    generate(ram);
}

void beNDMWMdlMapCursor::onUpdateRam(beBaseInfoRam *ram)
{
    static const char *openSequences[] = { "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03" };
    igVec3f position;
    igVec3f mapPosition;
    bool hasPlayer;
    bool isShown;
    hasPlayer = false;
    position = g_vec3Zero;
    isShown = false;
    _messenger->sendRam("PLAYER", ram->_ramNo, "GETMATRIX");
    if (_messenger->getMatrixCount() != 0) {
        igMatrix44f playerMatrix = _messenger->getMatrix(0);
        igMatrix44f_GetTranslation(playerMatrix.m, position.vec);
        hasPlayer = true;
    }
    switch (ram->_st0) {
    case 0:
        if (hasPlayer) {
            int ramNo = ram->_ramNo;
            _messenger->sendNamed("MODELCTRL", ram->_parentInfo->getName(), ramNo, openSequences[ramNo]);
            isShown = true;
            ram->_st0 = 1;
            ram->_st3 = 0;
            ram->_st2 = 0;
            ram->_st1 = 0;
        }
        break;
    case 1:
        if (!(hasPlayer & 0xFF)) {
            int ramNo = ram->_ramNo;
            _messenger->sendNamed("MODELCTRL", ram->_parentInfo->getName(), ramNo, "SQ_CLOSE");
            ram->_st0 = 0;
            ram->_st3 = 0;
            ram->_st2 = 0;
            ram->_st1 = 0;
        }
        isShown = true;
        break;
    }
    if (isShown) {
        _messenger->sendGroup("MAPBASE", "GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            igMatrix44f mapMatrix = _messenger->getMatrix(0);
            igMatrix44f_GetTranslation(mapMatrix.m, mapPosition.vec);
            position += mapPosition;
            beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
            position[1] = 0.0f;
            igMatrix44f_SetTranslation(data->_node->_m.m, position.vec);
        }
    }
}
}
}
