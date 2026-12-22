#ifndef DW4_CORE_IGNONREFCOUNTEDTHREADLIST_H
#define DW4_CORE_IGNONREFCOUNTEDTHREADLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igThread.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igNonRefCountedThreadList : public Core::igTNonRefCountedObjectList<igThread> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedThreadList)
};
}
}

#endif
