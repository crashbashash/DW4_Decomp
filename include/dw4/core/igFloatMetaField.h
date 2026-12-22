#ifndef DW4_CORE_IGFLOATMETAFIELD_H
#define DW4_CORE_IGFLOATMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igFloatMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igFloatMetaField)
    IG_METAFIELD_SETUP(igFloatMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(float def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, float val) const { *(float *)((char *)obj + _offset) = val; }
    inline float get(igObject *obj) const { return *(float *)((char *)obj + _offset); }
};
}
}

#endif
