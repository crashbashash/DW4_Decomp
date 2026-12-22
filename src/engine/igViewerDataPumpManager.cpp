#include "dw4/support/reflected.h"

namespace Gap {
namespace Viewer {

bool igViewerDataPumpManager::appendInfo(igInfo *info) {
    if (info->isOfType(Gap::Utils::igDataPumpInfo::getClassMeta())) {
        _dataPumpManager->appendInfo((Gap::Utils::igDataPumpInfo *)info);
        _insight->schedule(this);
        return true;
    }
    return false;
}

void igViewerDataPumpManager::removeAllInfos() {
    _dataPumpManager->_dataPumpList->removeAll();
    _insight->unschedule(this);
}

void igViewerDataPumpManager::update() {
    _dataPumpManager->update(_insight->_worldTime);
}

void igViewerDataPumpManager::begin() {
}

void igViewerDataPumpManager::end() {
}

void igViewerDataPumpManager::registerToInsight() {
}

void igViewerDataPumpManager::unRegisterFromInsight() {
}
}
}
