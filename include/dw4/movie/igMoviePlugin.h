#ifndef DW4_MOVIE_IGMOVIEPLUGIN_H
#define DW4_MOVIE_IGMOVIEPLUGIN_H

#include "dw4/insight/igInsightPlugin.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/movie/igMovieManager.h"

namespace Gap {
/* Registers the movie manager with the core. 12 bytes. */
class igMoviePlugin : public igInsightPlugin {
public:
    igSmartPointer<igMovieManager> _movieManager;  /* +8 */
    IG_OBJECT_DEFINE(igMoviePlugin)
private:
    static igMetaField *k_movieManager;
public:
    virtual void registerPlugin(igInsightCore *insight);
    virtual void unregisterPlugin(igInsightCore *insight);
};
}

#endif
