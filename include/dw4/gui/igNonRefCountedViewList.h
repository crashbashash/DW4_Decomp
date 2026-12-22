#ifndef DW4_GUI_IGNONREFCOUNTEDVIEWLIST_H
#define DW4_GUI_IGNONREFCOUNTEDVIEWLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igView.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igNonRefCountedViewList : public Core::igTNonRefCountedObjectList<igView> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedViewList)
};
}
}

#endif
