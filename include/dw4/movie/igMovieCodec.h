#ifndef DW4_MOVIE_IGMOVIECODEC_H
#define DW4_MOVIE_IGMOVIECODEC_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/movie/igMovieInfo.h"

namespace Gap {
/* Plays one format of movie. 12 bytes. */
class igMovieCodec : public igNamedObject {
public:
    IG_OBJECT_DEFINE(igMovieCodec)
    virtual bool isReentrant();
    virtual void setContext(igVisualContext *visualContext, igAudioContext *audioContext);
    virtual bool loadMovie(igMovieInfo *mi);
    virtual bool unloadMovie(igMovieInfo *mi);
    virtual bool playMovie(igMovieInfo *mi);
    virtual bool pauseMovie(igMovieInfo *mi, igMovieInfo::IG_MOVIE_STATE state = igMovieInfo::IG_MOVIE_PAUSE);
    virtual bool nextFrame(igMovieInfo *mi);
    virtual bool initializeDrawing(igMovieInfo *mi, igSmartPointer<igVisualContext> visualContext);
    virtual bool releaseDrawing(igMovieInfo *mi); /* our name */
};
}

#endif
