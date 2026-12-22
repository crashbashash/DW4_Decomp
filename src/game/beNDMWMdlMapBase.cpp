#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlMapBase.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* The map of the map screen, moved so that the middle of the players stays in place. */
bool beNDMWMdlMapBase::isKind(const char *kind)
{
    return strcmp(kind, "KIND_MAPBASE") == 0;
}

void beNDMWMdlMapBase::registerReceiver(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "MAPBASE");
}

/* GENERATE makes the model's work. The message may name the model that the hits of this one are credited to, by its name
 * and number. */
void beNDMWMdlMapBase::onGenerate(beBaseInfoRam *ram)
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

void beNDMWMdlMapBase::onUpdateRam(beBaseInfoRam *ram)
{
    igVec3f middle = g_vec3Zero;
    _messenger->sendGroup("PLAYER", "GETMATRIX");
    if (_messenger->getMatrixCount() != 0) {
        int count = _messenger->getMatrixCount();
        for (int i = 0; i < count; i++) {
            igVec3f position;
            igMatrix44f matrix = _messenger->getMatrix(i);
            matrix.getTranslation(position);
            middle += position;
        }
        switch (count) {
        case 0: break;
        case 1: break;
        case 2: middle[0] /= 2.0f; middle[2] /= 2.0f; break;
        case 3: middle[0] /= 3.0f; middle[2] /= 3.0f; break;
        case 4: middle[0] /= 4.0f; middle[2] /= 4.0f; break;
        }
        middle[0] = -middle[0];
        middle[1] = 0.0f;
        middle[2] = -middle[2];
    }
    ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m.setTranslation(middle);
}
}
}
