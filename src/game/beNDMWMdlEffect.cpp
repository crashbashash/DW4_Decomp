#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlEffect.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* An effect: a model that starts on the model shooting or showing it. */
bool beNDMWMdlEffect::isKind(const char *kind)
{
    return strcmp(kind, "KIND_EFFECT") == 0;
}

/* An effect joins no group of receivers of its own, as the players and enemies do. */
void beNDMWMdlEffect::registerReceiver(beBaseInfoRam *ram)
{
}

/* GENERATE: gives the new model its work, then puts it at the place on its parent that the message names. */
void beNDMWMdlEffect::onGenerate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    igSmartPointer<beModelCtrlInfoWork> work(beModelCtrlInfoWork::_instantiateRefFromPool(userPool(this)));
    data->_work = work.p;
    generateFromParent(ram);
}
}
}
