#ifndef DW4_BASE_IGLISTENERLISTLIST_H
#define DW4_BASE_IGLISTENERLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/base/igListenerList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 20 bytes */
class igListenerListList : public Core::igTObjectList<igListenerList> {
public:
    IG_OBJECT_DEFINE(igListenerListList)
};
}
}

#endif
