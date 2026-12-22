namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlXdataChip::_Meta;
igMetaField *beNDMWShopCtrlXdataChip::k_itemBaseList;

beNDMWShopCtrlXdataChip *beNDMWShopCtrlXdataChip::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlXdataChip *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrlXdataChip::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlXdataChip::retrieveVTablePointer()
{
    beNDMWShopCtrlXdataChip temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlXdataChip::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlXdataChip::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWListCtrl::arkRegisterInternal,
        beNDMWListCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlXdataChip",
        sizeof(beNDMWShopCtrlXdataChip),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlXdataChip::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_itemBaseList" };
    static igMetaField **enumStorage[] = { &k_itemBaseList };
    static int offsets[] = { 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

