namespace Gap {
namespace Attrs {

igMetaObject *igTimeAttr::_Meta;
igMetaField *igTimeAttr::k_time;

igTimeAttr *igTimeAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTimeAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTimeAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTimeAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTimeAttr::retrieveVTablePointer()
{
    igTimeAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTimeAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTimeAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTimeAttr",
        sizeof(igTimeAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igTimeAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_time" };
    static igMetaField **enumStorage[] = { &k_time };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
