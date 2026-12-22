#ifndef DW4_CORE_IGVIRTUALCFUNCMETAFIELD_H
#define DW4_CORE_IGVIRTUALCFUNCMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igVirtualCFuncMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVirtualCFuncMetaField)
    IG_METAFIELD_SETUP(igVirtualCFuncMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    virtual int computeRequiredAlignment();
    virtual void resetByValue(igObject *src);
    virtual void resetByReference(igObject *src);
};
}
}

#endif
