namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect00::_Meta;
igMetaField *beNDMWShopSelect00::k_panelName;

beNDMWShopSelect00 *beNDMWShopSelect00::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect00 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect00::retrieveVTablePointer()
{
    beNDMWShopSelect00 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect00::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect00",
        sizeof(beNDMWShopSelect00),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopSelect00::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_panelName" };
    static igMetaField **enumStorage[] = { &k_panelName };
    static int offsets[] = { 112 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

