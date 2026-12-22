#ifndef DW4_GUI_IGCHARMETRICSLIST_H
#define DW4_GUI_IGCHARMETRICSLIST_H

#include "dw4/core/igTDataNoOperatorList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igCharMetrics.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igCharMetricsList : public Core::igTDataNoOperatorList<igCharMetrics> {
public:
    IG_OBJECT_DEFINE(igCharMetricsList)
private:
    static igMetaField *k_data;
};
}
}

#endif
