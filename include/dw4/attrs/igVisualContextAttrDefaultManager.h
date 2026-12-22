#ifndef DW4_ATTRS_IGVISUALCONTEXTATTRDEFAULTMANAGER_H
#define DW4_ATTRS_IGVISUALCONTEXTATTRDEFAULTMANAGER_H

#include "dw4/attrs/igAttrDefaultManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Attrs {
/* Defaults read from the state of a visual context. 12 bytes. */
class igVisualContextAttrDefaultManager : public igAttrDefaultManager {
public:
    igSmartPointer<igVisualContext> _visualContext; /* +8 */
    IG_OBJECT_DEFINE(igVisualContextAttrDefaultManager)
private:
    static igMetaField *k_visualContext;
public:
    inline void setVisualContext(igVisualContext *visualContextParam) { _visualContext = visualContextParam; }
    inline const igVisualContext *getVisualContext() const { return _visualContext; }
    virtual igSmartPointer<igAttr> createDefaultAttr(igMetaObject *meta, int unitID) const;
};
}
}

#endif
