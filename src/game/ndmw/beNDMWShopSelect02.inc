namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect02::_Meta;
igMetaField *beNDMWShopSelect02::k_playerNoList;

beNDMWShopSelect02 *beNDMWShopSelect02::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect02 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect02::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect02::retrieveVTablePointer()
{
    beNDMWShopSelect02 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect02::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect02::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect02",
        sizeof(beNDMWShopSelect02),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopSelect02::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_playerNoList" };
    static igMetaField **enumStorage[] = { &k_playerNoList };
    static int offsets[] = { 112 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

