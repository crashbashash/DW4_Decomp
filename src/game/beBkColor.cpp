#include "dw4/support/reflected.h"
#include "dw4/game/beBkColor.h"
#include "dw4/game/beBkColorInfo.h"

extern "C" igMetaObject *beBkColor_GetMeta(void);


namespace Gap {
namespace Bec {

void beBkColor::prepare() {
    _isClear = 0;
}

igMetaObject *beBkColor::getInfoMeta()
{
    return Gap::Bec::beBkColorInfo::getClassMeta();
}

void beBkColor::updateRam(beBaseInfoRam *ram) {
    if (_isClear == 0) {
        Gap::Gfx::igVisualContext *context;
        igWindow *window = _insight->_window;
        beBkColorInfo *info = (beBkColorInfo *)_infoList->get(0);
        context = window->getVisualContext();
        context->setClearColor(info->_rgba);
        _isClear = 1;
    }
}
}
}

igMetaObject *beBkColor_GetMeta(void)
{
    return Gap::Bec::beBkColor::getClassMeta();
}

