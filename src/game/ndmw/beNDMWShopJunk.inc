namespace Gap {
namespace Bec {

beNDMWShopJunk *beNDMWShopJunk::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopJunk *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopJunk::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopJunk::retrieveVTablePointer()
{
    beNDMWShopJunk temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

igMetaObject *beNDMWShopJunk::_Meta;
igMetaField *beNDMWShopJunk::k_junkMenu;
igMetaField *beNDMWShopJunk::k_totalGift;
igMetaField *beNDMWShopJunk::k_junkItemList;

void beNDMWShopJunk::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopJunk::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWItemBaseList::arkRegister, 0 };

    _libNdmw_Init();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopJunk",
        sizeof(beNDMWShopJunk),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopJunk::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_junkMenu", "_totalGift", "_junkItemList" };
    static igMetaField **enumStorage[] = { &k_junkMenu, &k_totalGift, &k_junkItemList };
    static int offsets[] = { 84, 88, 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
