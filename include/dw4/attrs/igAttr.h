#ifndef DW4_ATTRS_IGATTR_H
#define DW4_ATTRS_IGATTR_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* A piece of drawing state in the scene graph, which it hands to the visual context when it is applied. 12 bytes. */
class igAttr : public igObject {
public:
    short _cachedAttrIndex;                        /* +8 */
    short _cachedUnitID;                           /* +10 */
    IG_ABSTRACT_OBJECT_DEFINE(igAttr)
private:
    static igMetaField *k_cachedAttrIndex;
protected:
    static igMetaField *k_cachedUnitID;
private:
    static short _gNextAttrIndex;
public:
    static void userRegister();
    virtual void userResetFields(bool resetPersistent);
    inline int getAttrIndex() const { return (int)_cachedAttrIndex; }
    static void registerClass(igMetaObject *meta);
    inline virtual void apply(igContext *context) {}
    inline virtual void apply(igVisualContext *vc) {}
    inline short getUnitID() const { return _cachedUnitID; }
    virtual void setUnitID(short id);
    inline virtual void synchronizeDefault(igVisualContext *vc) {}
    inline virtual void synchronizeDefault(igContext *context) {}
    inline virtual void reset() {}
    inline virtual void setup(igVisualContext *vc) {}
    inline virtual void setup(igContext *vc) {}
    inline virtual int getUnitCount(igCapabilityManager *capabilityManager) { return 1; }
    inline void setCachedUnitID(short id) { _cachedUnitID = id; }
    virtual void postFileRead();
private:
    static void arkRegisterUser();
};
}
}

/* Defines the function that an attribute's unit field calls when it is set by its descriptor: it keeps the unit the base
 * class caches the same. */
#define IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(cls) \
    void cls::synchronizeCachedUnitID(igObject *object) \
    { \
        ((igAttr *)object)->setCachedUnitID(((cls *)object)->getNonCachedUnitID()); \
    }

#endif
