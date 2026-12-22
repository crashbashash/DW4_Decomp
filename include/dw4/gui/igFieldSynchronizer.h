#ifndef DW4_GUI_IGFIELDSYNCHRONIZER_H
#define DW4_GUI_IGFIELDSYNCHRONIZER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igFieldChangeViewList.h"

namespace Gap {
namespace Gui {
/* Keeps fields of several models equal: a change of one goes to the others. 12 bytes. */
class igFieldSynchronizer : public igObject {
public:
    igSmartPointer<igFieldChangeViewList> _views;  /* +8 */
    IG_OBJECT_DEFINE(igFieldSynchronizer)
private:
    static igMetaField *k_views;
public:
    void appendModelAndField(igModel *model, igMetaField *field);
    inline int getCount() { return _views->getCount(); }
private:
    void synchronizeTo(igFieldChangeView *view);
public:
    friend class igFieldChangeView;
};
}
}

#endif
