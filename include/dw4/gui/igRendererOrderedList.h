#ifndef DW4_GUI_IGRENDERERORDEREDLIST_H
#define DW4_GUI_IGRENDERERORDEREDLIST_H

#include "dw4/core/igTDependencyOrderedList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igRenderer.h"

namespace Gap {
namespace Gui {
/* 28 bytes */
class igRendererOrderedList : public Core::igTDependencyOrderedList<igRenderer> {
public:
    IG_OBJECT_DEFINE(igRendererOrderedList)
};
}
}

#endif
