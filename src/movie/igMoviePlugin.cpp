#include "dw4/insight/igInsightCore.h"
#include "dw4/movie/igMoviePlugin.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"

namespace Gap {

void igMoviePlugin::registerPlugin(igInsightCore *insight) {
    igMemoryPool *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
    _movieManager = igMovieManager::_instantiateRefFromPool(pool);
    _movieManager->_audioDisabled = true;
    insight->registerManager(_movieManager);
}

void igMoviePlugin::unregisterPlugin(igInsightCore *insight) {
    insight->unRegisterManager(_movieManager);
}
}
