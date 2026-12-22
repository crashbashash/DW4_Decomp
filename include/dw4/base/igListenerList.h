#ifndef DW4_BASE_IGLISTENERLIST_H
#define DW4_BASE_IGLISTENERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/base/igListenerBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 20 bytes */
class igListenerList : public Core::igTObjectList<igListenerBase> {
public:
    IG_OBJECT_DEFINE(igListenerList)
};
}
}

#endif
