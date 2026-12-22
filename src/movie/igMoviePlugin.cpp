#include "dw4/support/reflected.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"

namespace Gap {

void igMoviePlugin::registerPlugin(Gap::Insight::igInsightCore *insight) {
    igMemoryPoolView *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
    _movieManager = igMovieManager::_instantiateRefFromPool(pool);
    _movieManager->_audioDisabled = true;
    insight->registerManager(_movieManager);
}

void igMoviePlugin::unregisterPlugin(Gap::Insight::igInsightCore *insight) {
    insight->unRegisterManager(_movieManager);
}
}
