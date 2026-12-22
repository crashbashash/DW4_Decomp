#ifndef DW4_CORE_IGTHREADLIST_H
#define DW4_CORE_IGTHREADLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igThread.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igThreadList : public Core::igTObjectList<igThread> {
public:
    IG_OBJECT_DEFINE(igThreadList)
};
}
}

#endif
