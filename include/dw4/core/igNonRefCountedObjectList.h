#ifndef DW4_CORE_IGNONREFCOUNTEDOBJECTLIST_H
#define DW4_CORE_IGNONREFCOUNTEDOBJECTLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igNonRefCountedObjectList : public Core::igTDataList<igObject *> {
public:
    igObject *search(igIntMetaField *field, int val) const;
    IG_OBJECT_DEFINE(igNonRefCountedObjectList)
private:
    static igMetaField *k_data;
    typedef igTDataList<igObject *> Parent;
public:
    inline virtual void preWrite() { clean(); }
    inline virtual igMetaObject *getElementType() const { return igObject::getClassMeta(); }
    inline int sortedFind(const igObject *obj) const { return Parent::sortedFind((igObject *const &)obj); }
    inline int sortedAdd(igObject *obj) { return Parent::sortedAdd(obj); }
};
}
}

#endif
