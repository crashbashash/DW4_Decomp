#ifndef DW4_SCENEGRAPH_IGLIGHTSTATESET_H
#define DW4_SCENEGRAPH_IGLIGHTSTATESET_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igLightStateAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* A group that switches lights on or off for what is below it. 36 bytes. */
class igLightStateSet : public igGroup {
public:
    igSmartPointer<igLightStateAttrList> _lightEnables; /* +32 */
    IG_OBJECT_DEFINE(igLightStateSet)
private:
    static igMetaField *k_lightEnables;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void reset();
};
}
}

#endif
