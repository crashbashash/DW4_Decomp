#ifndef DW4_CORE_IGBOOLMETAFIELD_H
#define DW4_CORE_IGBOOLMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igBoolMetaField : public igMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igBoolMetaField)
    IG_METAFIELD_SETUP(igBoolMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(bool def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, bool val) const { *(bool *)((char *)obj + _offset) = val; }
    inline bool get(igObject *obj) const { return *(bool *)((char *)obj + _offset); }
};
}
}

#endif
