#ifndef DW4_GUI_IGVIEW_H
#define DW4_GUI_IGVIEW_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Watches a model and is told of its changes. 12 bytes. */
class igView : public igObject {
public:
    igModel *_model;                               /* +8 */
    IG_ABSTRACT_OBJECT_DEFINE(igView)
protected:
    static igMetaField *k_model;
public:
    inline igModel *getModel() const { return _model; }
    void setModel(igModel *model);
    virtual int isCompatible(igModel *model) = 0;
protected:
    virtual void notify(const igNotifyEvent &event) = 0;
public:
    virtual void userRelease();
    friend class igModel;
};
}
}

#endif
