#ifndef DW4_CORE___INTERNALOBJECTLIST_H
#define DW4_CORE___INTERNALOBJECTLIST_H

#include "dw4/core/__internalNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 16 bytes */
class __internalObjectList : public __internalNonRefCountedObjectList {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(__internalObjectList)
private:
    static igMetaField *k_data;
public:
    void setCount(int cnt);
    int append(igObject *obj);
    void insert(int index, igObject *obj);
    void set(int index, igObject *obj);
};
}
}

#endif
