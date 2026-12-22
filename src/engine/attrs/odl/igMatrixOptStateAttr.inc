namespace Gap {
namespace Attrs {

igMetaObject *igMatrixOptStateAttr::_Meta;
igMetaField *igMatrixOptStateAttr::k_enabled;

igMatrixOptStateAttr *igMatrixOptStateAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMatrixOptStateAttr *)_Meta->createInstance(pool);
}

igMetaObject *igMatrixOptStateAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMatrixOptStateAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrixOptStateAttr::retrieveVTablePointer()
{
    igMatrixOptStateAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMatrixOptStateAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMatrixOptStateAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igMatrixOptStateAttr",
        sizeof(igMatrixOptStateAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMatrixOptStateAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_enabled" };
    static igMetaField **enumStorage[] = { &k_enabled };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
