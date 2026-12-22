#ifndef DW4_INSIGHT_IGINSIGHTPLUGIN_H
#define DW4_INSIGHT_IGINSIGHTPLUGIN_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* A library's part of the program, which registers its managers with the core. 8 bytes. */
class igInsightPlugin : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igInsightPlugin)
    virtual void registerPlugin(igInsightCore *insight) = 0;
    virtual void unregisterPlugin(igInsightCore *insight) = 0;
};
}
}

#endif
