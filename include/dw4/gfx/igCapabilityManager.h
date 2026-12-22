#ifndef DW4_GFX_IGCAPABILITYMANAGER_H
#define DW4_GFX_IGCAPABILITYMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* Answers what the graphics hardware can do. 8 bytes. */
class igCapabilityManager : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igCapabilityManager)
    virtual int getCapability(IG_GFX_CAPABILITY which) const = 0;
    virtual void detectDriverDatabaseProperties(igDriverDatabase *driverDB);
};
}
}

#endif
