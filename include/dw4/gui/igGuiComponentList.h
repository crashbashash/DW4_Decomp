#ifndef DW4_GUI_IGGUICOMPONENTLIST_H
#define DW4_GUI_IGGUICOMPONENTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igGuiComponent.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igGuiComponentList : public Core::igTObjectList<igGuiComponent> {
public:
    IG_OBJECT_DEFINE(igGuiComponentList)
};
}
}

#endif
