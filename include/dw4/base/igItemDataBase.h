#ifndef DW4_BASE_IGITEMDATABASE_H
#define DW4_BASE_IGITEMDATABASE_H
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Opt {

/* The items registered for one interfaced class, each beside the name it goes by (the kit's igOpt/igItemInterface.h). */
class igItemDataBase {
public:
    igSmartPointer<igMetaObject> _interfacedMeta;
    igSmartPointer<igMetaObjectList> _itemList;
    igSmartPointer<igStringRefList> _itemName;
    void *operator new(unsigned int size, void *address);
    void operator delete(void *address) {}
    igItemDataBase();
    ~igItemDataBase();
};
}
}

#endif
