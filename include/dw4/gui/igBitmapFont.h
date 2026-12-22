#ifndef DW4_GUI_IGBITMAPFONT_H
#define DW4_GUI_IGBITMAPFONT_H

#include "dw4/gui/igFont.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igCharMetricsList.h"

class igCharMetrics;
class igVec2f;

namespace Gap {
namespace Gui {
/* A font whose characters are parts of a texture. 36 bytes. */
class igBitmapFont : public igFont {
public:
    igSmartPointer<igCharMetricsList> _charMetricsList; /* +28 */
    igSmartPointer<igTextureBindAttr> _textureBind; /* +32 */
    IG_OBJECT_DEFINE(igBitmapFont)
private:
    static igMetaField *k_textureBind;
protected:
    static igMetaField *k_charMetricsList;
public:
    virtual void rasterize(igVertexArray *va, const char *string);
    virtual void rasterize(igVertexArray *va, const unsigned short *string);
    virtual int getCharTriangleCount(unsigned short c);
    virtual float getCharWidth(unsigned short c);
    virtual void userResetFields(bool resetPersistent);
    int getCharMetricsIndex(unsigned short c);
private:
    void rasterizeChar(igVertexArray *va, int offset, const igVec2f &position, const igCharMetrics &c);
};
}
}

#endif
