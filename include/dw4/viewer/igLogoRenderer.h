#ifndef DW4_VIEWER_IGLOGORENDERER_H
#define DW4_VIEWER_IGLOGORENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Viewer {
/* For the engine's logo at the start; in this build it draws nothing. 40 bytes. */
class igLogoRenderer : public igRenderer {
public:
    char _pad12[4];
    long long _time;                               /* +16 */
    igSmartPointer<igGeometryAttr> _geometryAttr;  /* +24 */
    igSmartPointer<igColorAttr> _colorAttr;        /* +28 */
    igSmartPointer<igAttrList> _attrList;          /* +32 */
    char _pad36[4];
    IG_OBJECT_DEFINE(igLogoRenderer)
private:
    static igMetaField *k_time;
public:
    static igMetaField *k_geometryAttr;
    static igMetaField *k_colorAttr;
    static igMetaField *k_attrList;
    virtual void traverse();
    virtual void initializeDrawing();
    virtual void terminateDrawing();
    virtual void draw();
};
}
}

#endif
