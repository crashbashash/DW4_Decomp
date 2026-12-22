namespace Gap {
namespace Attrs {

igMetaObject *igTextureCoordSourceAttr::_Meta;
igMetaField *igTextureCoordSourceAttr::k_mode;
igMetaField *igTextureCoordSourceAttr::k_texCoordIndex;
igMetaField *igTextureCoordSourceAttr::k_unitID;

igTextureCoordSourceAttr *igTextureCoordSourceAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureCoordSourceAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTextureCoordSourceAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureCoordSourceAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureCoordSourceAttr::retrieveVTablePointer()
{
    igTextureCoordSourceAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureCoordSourceAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureCoordSourceAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureCoordSourceAttr",
        sizeof(igTextureCoordSourceAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igTextureCoordSourceAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_mode", "_texCoordIndex", "_unitID" };
    static igMetaField **enumStorage[] = { &k_mode, &k_texCoordIndex, &k_unitID };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_COORD_SOURCE_GetMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_invarianceFunction = igTextureCoordSourceAttr::synchronizeCachedUnitID;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
