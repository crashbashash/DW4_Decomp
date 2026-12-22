#ifndef DW4_GUI_IGGEOMETRYELEMENT_H
#define DW4_GUI_IGGEOMETRYELEMENT_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/scenegraph/igGeometry.h"

namespace Gap {
namespace Gui {
/* A shape in the user interface that takes a size and a colour. 44 bytes. */
class igGeometryElement : public igObject {
public:
    igSmartPointer<igGeometry> _geometry;          /* +8 */
    igVec3f _defaultSize;                          /* +12 */
    igVec4f _color;                                /* +24 */
    igSmartPointer<igAttrList> _sharableAttrs;     /* +40 */
    IG_ABSTRACT_OBJECT_DEFINE(igGeometryElement)
protected:
    static igMetaField *k_geometry;
public:
    static igMetaField *k_defaultSize;
    static igMetaField *k_color;
    static igMetaField *k_sharableAttrs;
    inline igGeometry *getGeometry() const { return _geometry; }
    inline const igVec4f &getColor() const { return _color; }
    inline const igAttrList *getSharableAttrs() const { return _sharableAttrs; }
    virtual void setCurrentSize(const igVec3f &size) = 0;
    inline const igVec3f &getDefaultSize() const { return _defaultSize; }
    inline void setColor(const igVec4f &color) { _color = color; updateColor(); }
    virtual void updateColor() = 0;
};
}
}

#endif
