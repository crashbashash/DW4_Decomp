#ifndef DW4_ATTRS_IGTEXTURESTATEATTR_H
#define DW4_ATTRS_IGTEXTURESTATEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igTextureStateAttr : public igVisualAttribute {
public:
    bool _enabled;                                 /* +12 */
    char _pad13[3];
    int _unitID;                                   /* +16 */
    IG_OBJECT_DEFINE(igTextureStateAttr)
private:
    static igMetaField *k_enabled;
    static igMetaField *k_unitID;
    static void synchronizeCachedUnitID(igObject *obj);
public:
    virtual void apply(igVisualContext *vc);
    virtual void setState(bool enb);
    inline bool getState() const { return _enabled; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
};
}
}

#endif
