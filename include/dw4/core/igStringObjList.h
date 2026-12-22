#ifndef DW4_CORE_IGSTRINGOBJLIST_H
#define DW4_CORE_IGSTRINGOBJLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringObj.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igStringObjList : public Core::igTObjectList<igStringObj> {
public:
    IG_OBJECT_DEFINE(igStringObjList)
    int sortedFindByValue(const char *value, int (*stringCompare)(const char *, const char *)) const;
};
}
}

#endif
