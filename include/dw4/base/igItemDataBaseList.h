#ifndef DW4_BASE_IGITEMDATABASELIST_H
#define DW4_BASE_IGITEMDATABASELIST_H

#include "dw4/base/igTCompoundList.h"
#include "dw4/base/igItemDataBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 20 bytes */
class igItemDataBaseList : public Opt::igTCompoundList<igItemDataBase> {
public:
    IG_OBJECT_DEFINE(igItemDataBaseList)
private:
    static igMetaField *k_data;
};
}
}

#endif
