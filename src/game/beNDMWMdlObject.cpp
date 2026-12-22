#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlObject.h"
#include "dw4/game/beBaseInfoDataList.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* A thing on the map; the message may name the model its hits are credited to. */
bool beNDMWMdlObject::isKind(const char *kind)
{
    return strcmp(kind, "KIND_OBJECT") == 0;
}

void beNDMWMdlObject::registerReceiver(beBaseInfoRam *ram)
{
}

/* GENERATE makes the model's work. The message may name the model that the hits of this one are credited to, by its name
 * and number. */
void beNDMWMdlObject::onGenerate(beBaseInfoRam *ram)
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
}
}
