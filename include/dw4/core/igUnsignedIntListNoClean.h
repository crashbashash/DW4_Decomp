#ifndef DW4_CORE_IGUNSIGNEDINTLISTNOCLEAN_H
#define DW4_CORE_IGUNSIGNEDINTLISTNOCLEAN_H

#include "dw4/core/igUnsignedIntList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igUnsignedIntListNoClean : public igUnsignedIntList {
public:
    IG_OBJECT_DEFINE(igUnsignedIntListNoClean)
    inline virtual void clean() {}
};
}
}

#endif
