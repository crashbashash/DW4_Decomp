#ifndef DW4_GUI_IGDEFAULTASPECT_H
#define DW4_GUI_IGDEFAULTASPECT_H

#include "dw4/gui/igGuiComponentAspect.h"
#include "dw4/gui/igGuiComponentModel.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igDefaultAspectElementList.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* A look made of elements, each fitted to the component's size. 44 bytes. */
class igDefaultAspect : public igGuiComponentAspect {
public:
    igSmartPointer<igDefaultAspectElementList> _elementList; /* +40 */
    IG_OBJECT_DEFINE(igDefaultAspect)
private:
    static igMetaField *k_elementList;
public:
    inline igDefaultAspectElementList *getElementList() const { return _elementList; }
    virtual int isCompatible(igModel *model) { return model->isOfType(igGuiComponentModel::getClassTypeSafe()); }
protected:
    virtual void initialize();
public:
    virtual void uninitialize();
    virtual void modelChanged(const igNotifyEvent &event);
    virtual void notify(const igNotifyEvent &event);
    void updateSize();
private:
    void setSizes();
public:
    void setColors();
};
}
}

#endif
