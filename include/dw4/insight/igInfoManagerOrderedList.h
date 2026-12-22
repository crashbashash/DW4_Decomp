#ifndef DW4_INSIGHT_IGINFOMANAGERORDEREDLIST_H
#define DW4_INSIGHT_IGINFOMANAGERORDEREDLIST_H

#include "dw4/core/igTDependencyOrderedList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/insight/igInfoManager.h"

namespace Gap {
namespace Insight {
/* 28 bytes */
class igInfoManagerOrderedList : public Core::igTDependencyOrderedList<igInfoManager> {
public:
    IG_OBJECT_DEFINE(igInfoManagerOrderedList)
};
}
}

#endif
