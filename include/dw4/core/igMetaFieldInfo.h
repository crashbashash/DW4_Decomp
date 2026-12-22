#ifndef DW4_CORE_IGMETAFIELDINFO_H
#define DW4_CORE_IGMETAFIELDINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMetaFieldInfo : public igInfo {
public:
    IG_OBJECT_DEFINE(igMetaFieldInfo)
    virtual bool attemptResolve(igDirectory *parentDir, void *ref);
    virtual void *resolve(const char *key);
};
}
}

#endif
