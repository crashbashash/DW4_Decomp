#ifndef DW4_GUI_IGDEFAULTASPECTELEMENTLIST_H
#define DW4_GUI_IGDEFAULTASPECTELEMENTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igDefaultAspectElement.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igDefaultAspectElementList : public Core::igTObjectList<igDefaultAspectElement> {
public:
    IG_OBJECT_DEFINE(igDefaultAspectElementList)
};
}
}

#endif
