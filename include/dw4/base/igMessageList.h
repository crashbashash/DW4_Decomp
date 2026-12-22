#ifndef DW4_BASE_IGMESSAGELIST_H
#define DW4_BASE_IGMESSAGELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/base/igMessageBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 20 bytes */
class igMessageList : public Core::igTObjectList<igMessageBase> {
public:
    IG_OBJECT_DEFINE(igMessageList)
};
}
}

#endif
