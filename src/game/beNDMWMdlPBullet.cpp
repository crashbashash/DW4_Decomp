#include "dw4/game/beMessenger.h"
#include "dw4/game/beBaseInfoDataList.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* A player's bullet: a model that starts on the model shooting or showing it. */
bool beNDMWMdlPBullet::isKind(const char *kind)
{
    return strcmp(kind, "KIND_PBULLET") == 0;
}

void beNDMWMdlPBullet::registerReceiver(beBaseInfoRam *ram)
{
}

void beNDMWMdlPBullet::onGenerate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    igSmartPointer<beModelCtrlInfoWork> work(beModelCtrlInfoWork::_instantiateFromPool(userPool(this)));
    data->_work = work.p;
    generateFromParent(ram);
}
}
}
