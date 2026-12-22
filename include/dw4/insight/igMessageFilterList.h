#ifndef DW4_INSIGHT_IGMESSAGEFILTERLIST_H
#define DW4_INSIGHT_IGMESSAGEFILTERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/insight/igMessageFilter.h"

namespace Gap {
namespace Insight {
/* 20 bytes */
class igMessageFilterList : public Core::igTObjectList<igMessageFilter> {
public:
    IG_OBJECT_DEFINE(igMessageFilterList)
};
}
}

#endif
