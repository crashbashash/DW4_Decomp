#ifndef DW4_CORE_IGCHARLISTNOCLEAN_H
#define DW4_CORE_IGCHARLISTNOCLEAN_H

#include "dw4/core/igCharList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igCharListNoClean : public igCharList {
public:
    IG_OBJECT_DEFINE(igCharListNoClean)
    inline virtual void clean() {}
};
}
}

#endif
