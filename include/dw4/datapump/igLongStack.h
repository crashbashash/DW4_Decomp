#ifndef DW4_DATAPUMP_IGLONGSTACK_H
#define DW4_DATAPUMP_IGLONGSTACK_H

#include "dw4/datapump/igTDataStack.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* 20 bytes */
class igLongStack : public Utils::igTDataStack<long long> {
public:
    IG_OBJECT_DEFINE(igLongStack)
private:
    static igMetaField *k_data;
};
}
}

#endif
