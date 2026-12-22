#ifndef DW4_INSIGHT_IGINSIGHTPLUGINLIST_H
#define DW4_INSIGHT_IGINSIGHTPLUGINLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/insight/igInsightPlugin.h"

namespace Gap {
namespace Insight {
/* 20 bytes */
class igInsightPluginList : public Core::igTObjectList<igInsightPlugin> {
public:
    IG_OBJECT_DEFINE(igInsightPluginList)
};
}
}

#endif
