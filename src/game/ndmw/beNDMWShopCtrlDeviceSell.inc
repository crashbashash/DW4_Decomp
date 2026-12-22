namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlDeviceSell::_Meta;
igMetaField *beNDMWShopCtrlDeviceSell::k_decideList;

beNDMWShopCtrlDeviceSell *beNDMWShopCtrlDeviceSell::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlDeviceSell *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrlDeviceSell::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlDeviceSell::retrieveVTablePointer()
{
    beNDMWShopCtrlDeviceSell temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlDeviceSell::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlDeviceSell::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBoolList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWListCtrl::arkRegisterInternal,
        beNDMWListCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlDeviceSell",
        sizeof(beNDMWShopCtrlDeviceSell),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlDeviceSell::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_decideList" };
    static igMetaField **enumStorage[] = { &k_decideList };
    static int offsets[] = { 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

