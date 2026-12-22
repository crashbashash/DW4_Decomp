#ifndef DW4_GUI_IGRADIOGROUPSELECTEDOBSERVER_H
#define DW4_GUI_IGRADIOGROUPSELECTEDOBSERVER_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igModel.h"
#include "dw4/gui/igRadioGroupModel.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Switches the buttons of a group when its choice changes. 16 bytes. */
class igRadioGroupSelectedObserver : public igView {
public:
    igRadioGroup *_group;                          /* +12 */
    IG_OBJECT_DEFINE(igRadioGroupSelectedObserver)
private:
    static igMetaField *k_group;
public:
    inline void setGroup(igRadioGroup *groupParam) { _group = groupParam; }
    inline const igRadioGroup *getGroup() const { return _group; }
private:
    virtual int isCompatible(igModel *model) { return model->isOfType(igRadioGroupModel::getClassTypeSafe()); }
public:
    virtual void notify(const igNotifyEvent &event);
};
}
}

#endif
