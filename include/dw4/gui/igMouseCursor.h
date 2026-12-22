#ifndef DW4_GUI_IGMOUSECURSOR_H
#define DW4_GUI_IGMOUSECURSOR_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGeometryElement.h"
#include "dw4/maths/igVec2f.h"

namespace Gap {
namespace Gui {
/* The picture of the mouse pointer, and its hot spot. 20 bytes. */
class igMouseCursor : public igObject {
public:
    igSmartPointer<igGeometryElement> _geometryElement; /* +8 */
    igVec2f _offset;                               /* +12 */
    IG_OBJECT_DEFINE(igMouseCursor)
private:
    static igMetaField *k_geometryElement;
public:
    static igMetaField *k_offset;
    inline void setGeometryElement(igGeometryElement *geometryElementParam) { _geometryElement = geometryElementParam; }
    inline igGeometryElement *getGeometryElement() const { return _geometryElement; }
    inline void setOffset(const igVec2f &offset) { _offset = offset; }
    inline const igVec2f &getOffset() { return _offset; }
};
}
}

#endif
