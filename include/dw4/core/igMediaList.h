#ifndef DW4_CORE_IGMEDIALIST_H
#define DW4_CORE_IGMEDIALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igMedia.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMediaList : public Core::igTObjectList<igMedia> {
public:
    IG_OBJECT_DEFINE(igMediaList)
};
}
}

#endif
