#ifndef DW4_INSIGHT_IGINFOMANAGERLIST_H
#define DW4_INSIGHT_IGINFOMANAGERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/insight/igInfoManager.h"

namespace Gap {
namespace Insight {
/* 20 bytes */
class igInfoManagerList : public Core::igTObjectList<igInfoManager> {
public:
    IG_OBJECT_DEFINE(igInfoManagerList)
};
}
}

#endif
