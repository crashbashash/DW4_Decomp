#ifndef DW4_BASE_IGITEMINTERFACE_H
#define DW4_BASE_IGITEMINTERFACE_H

#include "dw4/base/igInterface.h"
#include "dw4/base/igItemDataBaseList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igMetaObjectListList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefListList.h"

namespace Gap {
namespace Opt {
/* Which items there are for which class. 52 bytes. */
class igItemInterface : public igInterface {
public:
    igSmartPointer<igItemDataBaseList> _itemDataBaseList; /* +32 */
    igSmartPointer<igMetaObjectList> _metaList;    /* +36 */
    igSmartPointer<igMetaObjectListList> _itemList; /* +40 */
    igSmartPointer<igStringRefListList> _itemNameList; /* +44 */
    unsigned int _currentKnownItem;                /* +48 */
    IG_OBJECT_DEFINE(igItemInterface)
private:
    static igMetaField *k_itemDataBaseList;
public:
    static igMetaField *k_metaList;
    static igMetaField *k_itemList;
    static igMetaField *k_itemNameList;
    static igMetaField *k_currentKnownItem;
    virtual void userResetFields(bool resetPersistent);
    virtual igSmartPointer<igItemBase> createItemBase(igStringRef itemName, igMetaObject *meta);
    virtual igSmartPointer<igItemBase> createItemBase(igMetaObject *itemType, igMetaObject *meta);
    virtual void appendInterfaceForType(igStringRef interfaceName, igMetaObject *interfaced, igMetaObject *item);
    virtual void appendInterfaceForTypes(igStringRef interfaceName, igMetaObject *interfaced, igMetaObject *item);
protected:
    void updateItemList();
    static void userArkUnregister();
    igMetaObject *getRegisteredItemBase(igStringRef itemName, igMetaObject *interfaced);
    void setRegisteredItemBase(igStringRef itemName, igMetaObject *interfaced, igMetaObject *newItem);
private:
    static void _classDestructor();
};
}
}

#endif
