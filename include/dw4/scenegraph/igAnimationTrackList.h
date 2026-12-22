#ifndef DW4_SCENEGRAPH_IGANIMATIONTRACKLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONTRACKLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationTrack.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationTrackList : public Core::igTObjectList<igAnimationTrack> {
public:
    IG_OBJECT_DEFINE(igAnimationTrackList)
};
}
}

#endif
