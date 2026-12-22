#ifndef DW4_SCENEGRAPH_IGAPPEARANCELIST_H
#define DW4_SCENEGRAPH_IGAPPEARANCELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAppearance.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAppearanceList : public Core::igTObjectList<igAppearance> {
public:
    IG_OBJECT_DEFINE(igAppearanceList)
};
}
}

#endif
