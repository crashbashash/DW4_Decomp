#ifndef DW4_ATTRS_IGLIGHTSTATEATTR_H
#define DW4_ATTRS_IGLIGHTSTATEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* One light on or off. 24 bytes. */
class igLightStateAttr : public igVisualAttribute {
public:
    igSmartPointer<igObject> _internal;            /* +12 */
    igSmartPointer<igLightAttr> _light;            /* +16 */
    bool _enabled;                                 /* +20 */
    char _pad21[3];
    IG_OBJECT_DEFINE(igLightStateAttr)
private:
    static igMetaField *k_internal;
    static igMetaField *k_light;
    static igMetaField *k_enabled;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setState(bool enb);
    inline bool getState() const { return _enabled; }
    inline void setLight(igLightAttr *li) { _light = li; }
    inline igLightAttr *getLight() const { return _light; }
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual void setup(igVisualContext *context);
};
}
}

#endif
