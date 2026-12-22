#ifndef DW4_BASE_IGOPTCONFIGURATION_H
#define DW4_BASE_IGOPTCONFIGURATION_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 8 bytes */
class igOptConfiguration : public igObject {
public:
    IG_OBJECT_DEFINE(igOptConfiguration)
    virtual igMemoryPool *getCreationMemoryPool(const igOptBase *opt) const;
};
}
}

#endif
