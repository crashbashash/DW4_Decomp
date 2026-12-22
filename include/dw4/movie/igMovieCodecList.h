#ifndef DW4_MOVIE_IGMOVIECODECLIST_H
#define DW4_MOVIE_IGMOVIECODECLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/movie/igMovieCodec.h"

namespace Gap {
/* 20 bytes */
class igMovieCodecList : public Core::igTObjectList<igMovieCodec> {
public:
    IG_OBJECT_DEFINE(igMovieCodecList)
};
}

#endif
