#ifndef DW4_MOVIE_IGMOVIEINFOLIST_H
#define DW4_MOVIE_IGMOVIEINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/movie/igMovieInfo.h"

namespace Gap {
/* 20 bytes */
class igMovieInfoList : public Core::igTObjectList<igMovieInfo> {
public:
    IG_OBJECT_DEFINE(igMovieInfoList)
};
}

#endif
