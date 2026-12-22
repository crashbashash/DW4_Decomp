namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopDevice::_Meta;
igMetaField *beNDMWShopDevice::k_salesList;

beNDMWShopDevice *beNDMWShopDevice::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopDevice *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopDevice::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopDevice::retrieveVTablePointer()
{
    beNDMWShopDevice temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWShopDevice::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopDevice::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWListCtrl::arkRegisterInternal,
        beNDMWListCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopDevice",
        sizeof(beNDMWShopDevice),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopDevice::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_salesList" };
    static igMetaField **enumStorage[] = { &k_salesList };
    static int offsets[] = { 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

