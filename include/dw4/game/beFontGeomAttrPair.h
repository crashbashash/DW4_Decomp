#ifndef DW4_GAME_BEFONTGEOMATTRPAIR_H
#define DW4_GAME_BEFONTGEOMATTRPAIR_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igGeometryAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* The place of one text in the scene: its category, its panel and the geometry of its letters. 20 bytes. */
class beFontGeomAttrPair : public igObject {
public:
    igStringRef _category;                         /* +8 */
    igStringRef _panel;                            /* +12 */
    igSmartPointer<igGeometryAttrList> _geomAttrs; /* +16 */
    IG_OBJECT_DEFINE(beFontGeomAttrPair)
private:
    static igMetaField *k_category;
public:
    static igMetaField *k_panel;
    static igMetaField *k_geomAttrs;
    inline void setCategory(const char *categoryParam) { _category = categoryParam; }
    inline void setPanel(const char *panelParam) { _panel = panelParam; }
};
}
}

#endif
