#ifndef DW4_GFX_IGVISUALCONTEXTCAPABILITYMANAGER_H
#define DW4_GFX_IGVISUALCONTEXTCAPABILITYMANAGER_H

#include "dw4/gfx/igCapabilityManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Gfx {
/* The answers of a visual context. 12 bytes. */
class igVisualContextCapabilityManager : public igCapabilityManager {
public:
    igSmartPointer<igVisualContext> _visualContext; /* +8 */
    IG_OBJECT_DEFINE(igVisualContextCapabilityManager)
private:
    static igMetaField *k_visualContext;
public:
    inline void setVisualContext(igVisualContext *visualContextParam) { _visualContext = visualContextParam; }
    inline const igVisualContext *getVisualContext() const { return _visualContext; }
    virtual int getCapability(IG_GFX_CAPABILITY which) const;
};
}
}

#endif
