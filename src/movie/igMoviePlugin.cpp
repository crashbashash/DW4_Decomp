#include "dw4/support/reflected.h"

#include "dw4/insight/igInsightCore.h"
#include "dw4/movie/igMovieManager.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
extern "C" void igMoviePlugin_Attach(igMoviePlugin *self, igInsightCore *insight);
extern "C" void igMoviePlugin_Detach(igMoviePlugin *self, igInsightCore *insight);
#include "dw4/movie/igMoviePlugin.h"
extern "C" igMetaObject *igMoviePlugin_GetMeta(void);

void igMoviePlugin_Attach(igMoviePlugin *self, igInsightCore *insight) {
    int allocator;
    igMovieManager *old;
    allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
    allocator = g_useOwnerAllocator != 0 ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
    old = (igMovieManager *)self->_movieManager;
    igObject::release(old);
    self->_movieManager = (int)igMovieManager_CreateInstance(allocator);
    ((igMovieManager *)self->_movieManager)->_audioDisabled = 1;
    ((Gap::Insight::igInsightCore *)insight)->registerManager((Gap::Insight::igInfoManager *)self->_movieManager);
}

void igMoviePlugin_Detach(igMoviePlugin *self, igInsightCore *insight) {
    ((Gap::Insight::igInsightCore *)insight)->unRegisterManager((Gap::Insight::igInfoManager *)self->_movieManager);
}

igMetaObject *igMoviePlugin_GetMeta(void)
{
    return g_igMoviePlugin_metaObject;
}

