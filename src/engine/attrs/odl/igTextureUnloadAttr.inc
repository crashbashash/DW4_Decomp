namespace Gap {
namespace Attrs {

igMetaObject *igTextureUnloadAttr::_Meta;
igMetaField *igTextureUnloadAttr::k_texture;
igMetaField *igTextureUnloadAttr::k_unitID;

igMetaObject *igTextureUnloadAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureUnloadAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureUnloadAttr::retrieveVTablePointer()
{
    igTextureUnloadAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureUnloadAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureUnloadAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTextureAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureUnloadAttr",
        sizeof(igTextureUnloadAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTextureUnloadAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_texture", "_unitID" };
    static igMetaField **enumStorage[] = { &k_texture, &k_unitID };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTextureAttr::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_invarianceFunction = igTextureUnloadAttr::synchronizeCachedUnitID;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
