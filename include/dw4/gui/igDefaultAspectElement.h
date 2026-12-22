#ifndef DW4_GUI_IGDEFAULTASPECTELEMENT_H
#define DW4_GUI_IGDEFAULTASPECTELEMENT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igColorChanger.h"
#include "dw4/gui/igGeometryElement.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Gui {
/* One element of a look: its shape, its colours, and how it is fitted. 32 bytes. */
class igDefaultAspectElement : public igObject {
public:
    enum FIT_MODE { LEFT_ALIGN, CENTER, RIGHT_ALIGN, FIT_TO_PARENT };
    igSmartPointer<igGeometryElement> _geometryElement; /* +8 */
    igSmartPointer<igColorChanger> _colorChanger;  /* +12 */
    igSmartPointer<igTransform> _transform;        /* +16 */
    FIT_MODE _fitMode;                             /* +20 */
    float _hMargin;                                /* +24 */
    float _vMargin;                                /* +28 */
    IG_OBJECT_DEFINE(igDefaultAspectElement)
    static igMetaEnum *getFIT_MODEMetaEnum();
private:
    static igMetaEnum *FIT_MODE_Meta;
public:
    static igMetaField *k_geometryElement;
    static igMetaField *k_colorChanger;
    static igMetaField *k_transform;
    static igMetaField *k_fitMode;
    static igMetaField *k_hMargin;
    static igMetaField *k_vMargin;
    void setSize(const igVec3f &size);
    inline void setColor(igGuiComponentModel *model) { _geometryElement->setColor(_colorChanger->getColor(model)); }
    igVec3f getMinSize();
};
}
}

#endif
