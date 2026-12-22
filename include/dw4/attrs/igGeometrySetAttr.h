#ifndef DW4_ATTRS_IGGEOMETRYSETATTR_H
#define DW4_ATTRS_IGGEOMETRYSETATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igGeometryAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Attrs {
/* Several geometries drawn as one, recorded into a render list the first time if its state allows it. 32 bytes. */
class igGeometrySetAttr : public igVisualAttribute {
public:
    enum ATTR_FLAGS { IMMEDIATE, USE_RENDER_LIST, USE_RENDER_LIST_DELETE_ORIGINAL };
    igSmartPointer<igVisualContext> _vc;           /* +12 */
    int _renderListHandle;                         /* +16 */
    igSmartPointer<igGeometryAttrList> _geometryAttrList; /* +20 */
    ATTR_FLAGS _renderListState;                   /* +24 */
    bool _drawState;                               /* +28 */
    char _pad29[3];
    IG_OBJECT_DEFINE(igGeometrySetAttr)
private:
    static igMetaField *k_vc;
    static igMetaField *k_renderListHandle;
    static igMetaField *k_geometryAttrList;
    static igMetaField *k_renderListState;
    static igMetaField *k_drawState;
public:
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual void reset();
    virtual void setup(igVisualContext *vc);
    virtual void setVisualContext(igVisualContext *vc);
protected:
    bool createRenderList(igVisualContext *vc);
public:
    static igMetaEnum *getATTR_FLAGSMetaEnum();
};
}
}

#endif
