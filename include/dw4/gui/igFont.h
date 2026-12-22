#ifndef DW4_GUI_IGFONT_H
#define DW4_GUI_IGFONT_H

#include "dw4/core/igNamedObject.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Gui {
/* Turns text into geometry. 28 bytes. */
class igFont : public igNamedObject {
public:
    float _height;                                 /* +12 */
    float _baseLine;                               /* +16 */
    igSmartPointer<igAttrList> _attrList;          /* +20 */
    unsigned int _vertexFlags;                     /* +24 */
    IG_ABSTRACT_OBJECT_DEFINE(igFont)
protected:
    static igMetaField *k_height;
public:
    static igMetaField *k_baseLine;
    static igMetaField *k_attrList;
    static igMetaField *k_vertexFlags;
    inline float getHeight() const { return _height; }
    inline float getBaseLine() const { return _baseLine; }
    int getTriangleCount(const char *string);
    int getTriangleCount(const unsigned short *string);
    virtual void rasterize(igVertexArray *va, const char *string) = 0;
    virtual void rasterize(igVertexArray *va, const unsigned short *string) = 0;
protected:
    virtual int getCharTriangleCount(unsigned short c) = 0;
public:
    virtual float getCharWidth(unsigned short c) = 0;
};
}
}

#endif
