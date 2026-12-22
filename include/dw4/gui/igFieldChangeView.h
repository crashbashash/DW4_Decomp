#ifndef DW4_GUI_IGFIELDCHANGEVIEW_H
#define DW4_GUI_IGFIELDCHANGEVIEW_H

#include "dw4/gui/igView.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Watches one field of one model for an igFieldSynchronizer. 20 bytes. */
class igFieldChangeView : public igView {
public:
    igFieldSynchronizer *_synchronizer;            /* +12 */
    igSmartPointer<igMetaField> _field;            /* +16 */
    IG_OBJECT_DEFINE(igFieldChangeView)
private:
    static igMetaField *k_synchronizer;
protected:
    static igMetaField *k_field;
public:
    inline void setSynchronizer(igFieldSynchronizer *synchronizerParam) { _synchronizer = synchronizerParam; }
    inline const igFieldSynchronizer *getSynchronizer() const { return _synchronizer; }
    inline void setField(igMetaField *fieldParam) { _field = fieldParam; }
    inline igMetaField *getField() const { return _field; }
    virtual void notify(const igNotifyEvent &event);
    virtual int isCompatible(igModel *model) { return true; }
private:
    void synchronizeTo(igModel *model, igMetaField *field);
public:
    friend class igFieldSynchronizer;
};
}
}

#endif
