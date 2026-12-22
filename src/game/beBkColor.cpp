#include "dw4/game/beBkColor.h"
#include "dw4/game/beBkColorInfo.h"
#include "dw4/insight/igInsightCore.h"



namespace Gap {
namespace Bec {

void beBkColor::prepare() {
    _isClear = 0;
}

igMetaObject *beBkColor::getInfoMeta()
{
    return beBkColorInfo::getClassMeta();
}

void beBkColor::updateRam(beBaseInfoRam *ram) {
    if (!_isClear) {
        igVisualContext *context;
        igWindow *window = _insight->_window;
        beBkColorInfo *info = (beBkColorInfo *)_infoList->get(0);
        context = window->getVisualContext();
        context->setClearColor(info->_rgba);
        _isClear = 1;
    }
}
}
}
