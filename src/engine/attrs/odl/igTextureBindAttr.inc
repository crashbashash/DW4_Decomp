namespace Gap {
namespace Attrs {

igMetaObject *igTextureBindAttr::_Meta;
igMetaField *igTextureBindAttr::k_texture;
igMetaField *igTextureBindAttr::k_unitID;

igTextureBindAttr *igTextureBindAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureBindAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTextureBindAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureBindAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureBindAttr::retrieveVTablePointer()
{
    igTextureBindAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Attrs {

void igTextureBindAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureBindAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTextureAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureBindAttr",
        sizeof(igTextureBindAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igTextureBindAttr::arkRegisterInitialize()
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
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_invarianceFunction = igTextureBindAttr::synchronizeCachedUnitID;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igTextureBindAttr::arkRegisterUser()
{
    userRegister();
}
}
}
