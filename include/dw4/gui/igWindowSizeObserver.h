#ifndef DW4_GUI_IGWINDOWSIZEOBSERVER_H
#define DW4_GUI_IGWINDOWSIZEOBSERVER_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* 12 bytes */
class igWindowSizeObserver : public igView {
public:
    IG_OBJECT_DEFINE(igWindowSizeObserver)
    virtual int isCompatible(igModel *model);
protected:
    virtual void notify(const igNotifyEvent &event);
};
}
}

#endif
