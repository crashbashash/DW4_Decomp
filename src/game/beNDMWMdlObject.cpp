#include "dw4/game/beMessenger.h"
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

void beNDMWMdlObject::onGenerate(beBaseInfoRam *ram)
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
}
}
