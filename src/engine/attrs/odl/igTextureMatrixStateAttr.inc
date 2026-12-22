namespace Gap {
namespace Attrs {

igMetaObject *igTextureMatrixStateAttr::_Meta;
igMetaField *igTextureMatrixStateAttr::k_enabled;
igMetaField *igTextureMatrixStateAttr::k_unitID;

igTextureMatrixStateAttr *igTextureMatrixStateAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureMatrixStateAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTextureMatrixStateAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureMatrixStateAttr::retrieveVTablePointer()
{
    igTextureMatrixStateAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureMatrixStateAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureMatrixStateAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureMatrixStateAttr",
        sizeof(igTextureMatrixStateAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igTextureMatrixStateAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_enabled", "_unitID" };
    static igMetaField **enumStorage[] = { &k_enabled, &k_unitID };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_invarianceFunction = igTextureMatrixStateAttr::synchronizeCachedUnitID;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
