#include "dw4/movie/igMovieCodec.h"

/* The base codec supports nothing; a concrete codec overrides what it can. */

namespace Gap {

bool igMovieCodec::isReentrant()
{
    return false;
}

void igMovieCodec::setContext(igVisualContext *visualContext, igAudioContext *audioContext)
{
}

bool igMovieCodec::loadMovie(igMovieInfo *mi)
{
    return false;
}

bool igMovieCodec::unloadMovie(igMovieInfo *mi)
{
    return false;
}

bool igMovieCodec::playMovie(igMovieInfo *mi)
{
    return false;
}

bool igMovieCodec::pauseMovie(igMovieInfo *mi, igMovieInfo::IG_MOVIE_STATE state)
{
    return false;
}

bool igMovieCodec::nextFrame(igMovieInfo *mi)
{
    return false;
}

bool igMovieCodec::initializeDrawing(igMovieInfo *mi, igSmartPointer<igVisualContext> visualContext)
{
    return false;
}

bool igMovieCodec::releaseDrawing(igMovieInfo *mi)
{
    return false;
}
}

