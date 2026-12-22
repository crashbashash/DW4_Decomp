#ifndef DW4_GUI_IGRADIOGROUP_H
#define DW4_GUI_IGRADIOGROUP_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igOnOffValueObserverList.h"
#include "dw4/gui/igRadioGroupModel.h"
#include "dw4/gui/igRadioGroupSelectedObserver.h"

namespace Gap {
namespace Gui {
/* Buttons of which one at most is on. 32 bytes. */
class igRadioGroup : public igObject {
public:
    igSmartPointer<igRadioGroupModel> _model;      /* +8 */
    igSmartPointer<igRadioGroupSelectedObserver> _selectedObserver; /* +12 */
    igSmartPointer<igOnOffValueObserverList> _observerList; /* +16 */
    bool _alwaysSelected;                          /* +20 */
    char _pad21[3];
    int _lastSelected;                             /* +24 */
    int _defaultSelected;                          /* +28 */
    IG_OBJECT_DEFINE(igRadioGroup)
private:
    static igMetaField *k_model;
public:
    static igMetaField *k_selectedObserver;
    static igMetaField *k_observerList;
    static igMetaField *k_alwaysSelected;
    static igMetaField *k_lastSelected;
    static igMetaField *k_defaultSelected;
    inline const igOnOffValueObserverList *getObserverList() const { return _observerList; }
    inline void setAlwaysSelected(bool alwaysSelectedParam) { _alwaysSelected = alwaysSelectedParam; }
    inline bool getAlwaysSelected() const { return _alwaysSelected; }
    inline void setDefaultSelected(int defaultSelectedParam) { _defaultSelected = defaultSelectedParam; }
    inline int getDefaultSelected() const { return _defaultSelected; }
    inline int getSelected() { return _model->_selected; }
    inline igRadioGroupModel *getRadioModel() const { return _model; }
private:
    void globalValueChanged();
public:
    void itemValueChanged(igOnOffValueObserver *observer);
    virtual void userResetFields(bool resetPersistent);
    friend class igOnOffValueObserver;
    friend class igRadioGroupSelectedObserver;
};
}
}

#endif
