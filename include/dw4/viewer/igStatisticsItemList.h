#ifndef DW4_VIEWER_IGSTATISTICSITEMLIST_H
#define DW4_VIEWER_IGSTATISTICSITEMLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/viewer/igStatisticsItem.h"

namespace Gap {
namespace Viewer {
/* 20 bytes */
class igStatisticsItemList : public Core::igTObjectList<igStatisticsItem> {
public:
    IG_OBJECT_DEFINE(igStatisticsItemList)
};
}
}

#endif
