#ifndef DW4_MOVIE_IGMOVIERENDERER_H
#define DW4_MOVIE_IGMOVIERENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
/* Draws the movies. 16 bytes. */
class igMovieRenderer : public igRenderer {
public:
    igSmartPointer<igMovieManager> _movieManager;  /* +12 */
    IG_OBJECT_DEFINE(igMovieRenderer)
private:
    static igMetaField *k_movieManager;
public:
    inline void setMovieManager(igMovieManager *movieManagerParam);
    virtual void initializeDrawing();
    virtual void terminateDrawing();
    virtual void traverse();
    virtual void draw();
};
}

#endif
