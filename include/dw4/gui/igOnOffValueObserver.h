#ifndef DW4_GUI_IGONOFFVALUEOBSERVER_H
#define DW4_GUI_IGONOFFVALUEOBSERVER_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igModel.h"
#include "dw4/gui/igOnOffModel.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Watches one button of a radio group. 16 bytes. */
class igOnOffValueObserver : public igView {
public:
    igRadioGroup *_group;                          /* +12 */
    IG_OBJECT_DEFINE(igOnOffValueObserver)
private:
    static igMetaField *k_group;
public:
    inline void setGroup(igRadioGroup *groupParam) { _group = groupParam; }
    inline const igRadioGroup *getGroup() const { return _group; }
private:
    virtual int isCompatible(igModel *model) { return model->isOfType(igOnOffModel::getClassTypeSafe()); }
public:
    virtual void notify(const igNotifyEvent &event);
    void setSelected(bool selected);
    friend class igRadioGroup;
};
}
}

#endif
