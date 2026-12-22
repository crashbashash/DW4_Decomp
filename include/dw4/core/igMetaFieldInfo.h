#ifndef DW4_CORE_IGMETAFIELDINFO_H
#define DW4_CORE_IGMETAFIELDINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* Finds metafields by the name of their class and their own, for files that refer to one. 20 bytes. */
class igMetaFieldInfo : public igInfo {
public:
    IG_OBJECT_DEFINE(igMetaFieldInfo)
    virtual bool attemptResolve(igDirectory *parentDir, void *ref);
    virtual void *resolve(const char *key);
};
}
}

#endif
