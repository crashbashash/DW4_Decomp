namespace Gap {
namespace Attrs {

igMetaObject *igProjectionMatrixAttr::_Meta;
igMetaField *igProjectionMatrixAttr::k_m;

igProjectionMatrixAttr *igProjectionMatrixAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igProjectionMatrixAttr *)_Meta->createInstance(pool);
}

igMetaObject *igProjectionMatrixAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igProjectionMatrixAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igProjectionMatrixAttr::retrieveVTablePointer()
{
    igProjectionMatrixAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igProjectionMatrixAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igProjectionMatrixAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igProjectionMatrixAttr",
        sizeof(igProjectionMatrixAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igProjectionMatrixAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_m" };
    static igMetaField **enumStorage[] = { &k_m };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                          igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
