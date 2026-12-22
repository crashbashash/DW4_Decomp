#ifndef DW4_GFX_IGGENERICCAPABILITYMANAGER_H
#define DW4_GFX_IGGENERICCAPABILITYMANAGER_H

#include "dw4/gfx/igCapabilityManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* The answers where there is no visual context to ask. 8 bytes. */
class igGenericCapabilityManager : public igCapabilityManager {
public:
    IG_OBJECT_DEFINE(igGenericCapabilityManager)
    virtual int getCapability(IG_GFX_CAPABILITY which) const;
};
}
}

#endif
