namespace Gap {
namespace Attrs {

igMetaObject *igTextureMatrixAttr::_Meta;
igMetaField *igTextureMatrixAttr::k_m;
igMetaField *igTextureMatrixAttr::k_unitID;
igMetaField *igTextureMatrixAttr::k_outputElementCount;
igMetaField *igTextureMatrixAttr::k_isProjective;

igTextureMatrixAttr *igTextureMatrixAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureMatrixAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTextureMatrixAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureMatrixAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureMatrixAttr::retrieveVTablePointer()
{
    igTextureMatrixAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureMatrixAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureMatrixAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureMatrixAttr",
        sizeof(igTextureMatrixAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igTextureMatrixAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_m", "_unitID", "_outputElementCount", "_isProjective" };
    static igMetaField **enumStorage[] = { &k_m, &k_unitID, &k_outputElementCount, &k_isProjective };
    static int offsets[] = { 12, 76, 80, 82 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                          igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_invarianceFunction = igTextureMatrixAttr::synchronizeCachedUnitID;
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

