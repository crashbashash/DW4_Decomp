#ifndef DW4_GUI_IGTEXTELEMENT_H
#define DW4_GUI_IGTEXTELEMENT_H

#include "dw4/gui/igGeometryElement.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/gui/igFont.h"

class igVec3f;

namespace Gap {
namespace Gui {
/* A text in the user interface. 56 bytes. */
class igTextElement : public igGeometryElement {
public:
    igSmartPointer<igFont> _font;                  /* +44 */
    igSmartPointer<igGeometryAttr> _geometryAttr;  /* +48 */
    igStringRef _text;                             /* +52 */
    IG_OBJECT_DEFINE(igTextElement)
private:
    static igMetaField *k_font;
public:
    static igMetaField *k_geometryAttr;
    static igMetaField *k_text;
    inline igFont *getFont() const { return _font; }
    virtual void setCurrentSize(const igVec3f &size);
    virtual void updateColor();
};
}
}

#endif
