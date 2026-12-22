#ifndef DW4_CORE_IGDOUBLEMETAFIELD_H
#define DW4_CORE_IGDOUBLEMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igDoubleMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igDoubleMetaField)
    IG_METAFIELD_SETUP(igDoubleMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(double def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, double val) const { *(double *)((char *)obj + _offset) = val; }
    inline double get(igObject *obj) const { return *(double *)((char *)obj + _offset); }
};
}
}

#endif
