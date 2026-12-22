#ifndef DW4_CORE_IGINTLISTNOCLEAN_H
#define DW4_CORE_IGINTLISTNOCLEAN_H

#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igIntListNoClean : public igIntList {
public:
    IG_OBJECT_DEFINE(igIntListNoClean)
    inline virtual void clean() {}
};
}
}

#endif
