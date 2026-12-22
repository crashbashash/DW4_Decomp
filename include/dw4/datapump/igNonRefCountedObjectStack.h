#ifndef DW4_DATAPUMP_IGNONREFCOUNTEDOBJECTSTACK_H
#define DW4_DATAPUMP_IGNONREFCOUNTEDOBJECTSTACK_H

#include "dw4/datapump/igTDataStack.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* 20 bytes */
class igNonRefCountedObjectStack : public Utils::igTDataStack<igObject *> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedObjectStack)
private:
    static igMetaField *k_data;
};
}
}

#endif
