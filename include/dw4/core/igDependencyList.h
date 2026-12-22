#ifndef DW4_CORE_IGDEPENDENCYLIST_H
#define DW4_CORE_IGDEPENDENCYLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igDependencyList : public Core::igTDataList<igDependency> {
public:
    IG_OBJECT_DEFINE(igDependencyList)
private:
    static igMetaField *k_data;
};
}
}

#endif
