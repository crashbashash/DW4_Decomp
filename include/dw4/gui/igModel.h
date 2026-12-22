#ifndef DW4_GUI_IGMODEL_H
#define DW4_GUI_IGMODEL_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igNonRefCountedViewList.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Data that views watch: a change is reported to each of them. 12 bytes. */
class igModel : public igObject {
public:
    igSmartPointer<igNonRefCountedViewList> _views; /* +8 */
    IG_OBJECT_DEFINE(igModel)
private:
    static igMetaField *k_views;
public:
    void appendView(igView *view);
    void removeView(igView *view);
protected:
    virtual void userRelease();
public:
    void notifyAllViews(const igNotifyEvent &event);
    friend class igView;
};
}
}

#endif
