#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlEffect.h"
#include "dw4/game/beBaseInfoDataList.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* An effect: a model that starts on the model shooting or showing it. */
bool beNDMWMdlEffect::isKind(const char *kind)
{
    return strcmp(kind, "KIND_EFFECT") == 0;
}

void beNDMWMdlEffect::registerReceiver(beBaseInfoRam *ram)
{
}

void beNDMWMdlEffect::onGenerate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    igSmartPointer<beModelCtrlInfoWork> work(beModelCtrlInfoWork::_instantiateRefFromPool(userPool(this)));
    data->_work = work.p;
    generateFromParent(ram);
}
}
}
