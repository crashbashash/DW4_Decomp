#ifndef DW4_CORE_IGCONTEXTEXT_H
#define DW4_CORE_IGCONTEXTEXT_H

#include "dw4/core/igContext.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* An ability of a context that not every platform has. Code asks the context for it by its class. 20 bytes. */
class igContextExt : public igContext {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igContextExt)
    inline virtual bool checkContextRequirements(igContext *context) { return true; }
    inline virtual void setContext(igContext *context) {}
};
}
}

#endif
