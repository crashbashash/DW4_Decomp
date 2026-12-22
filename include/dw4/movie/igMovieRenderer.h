#ifndef DW4_IGMOVIERENDERER_H
#define DW4_IGMOVIERENDERER_H

#include "dw4/support/reflected.h"

namespace Gap {

/* igMovieManager holds an igMovieRenderer and comes after it. */
inline void igMovieRenderer::setMovieManager(igMovieManager *movieManagerParam) {
    _movieManager = movieManagerParam;
}
}

#endif
