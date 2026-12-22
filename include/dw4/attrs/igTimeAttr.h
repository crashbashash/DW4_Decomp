#ifndef DW4_ATTRS_IGTIMEATTR_H
#define DW4_ATTRS_IGTIMEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* The time that the visual context draws for. 24 bytes. */
class igTimeAttr : public igVisualAttribute {
public:
    char _pad12[4];
    long long _time;                               /* +16 */
    IG_OBJECT_DEFINE(igTimeAttr)
private:
    static igMetaField *k_time;
public:
    virtual void apply(igVisualContext *rc);
    inline void set(long long time) { _time = time; }
    inline long long get() { return _time; }
    virtual void synchronizeDefault(igVisualContext *visualContext);
};
}
}

#endif
