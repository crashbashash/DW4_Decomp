#include "dw4/support/reflected.h"

/* The base codec supports nothing; a concrete codec overrides what it can. */

namespace Gap {

int igMovieCodec::isReentrant()
{
    return 0;
}

void igMovieCodec::setContext(Gap::Gfx::igVisualContext *visualContext, Gap::Audio::igAudioContext *audioContext)
{
}

int igMovieCodec::loadMovie(igMovieInfo *mi)
{
    return 0;
}

int igMovieCodec::unloadMovie(igMovieInfo *mi)
{
    return 0;
}

int igMovieCodec::playMovie(igMovieInfo *mi)
{
    return 0;
}

int igMovieCodec::pauseMovie(igMovieInfo *mi, igMovieInfo::IG_MOVIE_STATE state)
{
    return 0;
}

int igMovieCodec::nextFrame(igMovieInfo *mi)
{
    return 0;
}

int igMovieCodec::initializeDrawing(igMovieInfo *mi, igSmartPointer<Gap::Gfx::igVisualContext> visualContext)
{
    return 0;
}

int igMovieCodec::releaseDrawing(igMovieInfo *mi)
{
    return 0;
}
}

