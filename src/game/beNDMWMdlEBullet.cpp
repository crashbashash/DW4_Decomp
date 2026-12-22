#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlEBullet.h"
#include "dw4/game/beBaseInfoDataList.h"
#include <string.h>

namespace Gap {
namespace Bec {

/* An enemy's bullet: a model that starts on the model shooting or showing it. */
bool beNDMWMdlEBullet::isKind(const char *kind)
{
    return strcmp(kind, "KIND_EBULLET") == 0;
}

void beNDMWMdlEBullet::registerReceiver(beBaseInfoRam *ram)
{
}

void beNDMWMdlEBullet::onGenerate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    igSmartPointer<beModelCtrlInfoWork> work(beModelCtrlInfoWork::_instantiateRefFromPool(userPool(this)));
    data->_work = work.p;
    generateFromParent(ram);
}
}
}
