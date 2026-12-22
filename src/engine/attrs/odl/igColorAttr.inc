namespace Gap {
namespace Attrs {

igMetaObject *igColorAttr::_Meta;
igMetaField *igColorAttr::k_color;
igMetaField *igColorAttr::k_colorPacked;

igColorAttr *igColorAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igColorAttr *)_Meta->createInstance(pool);
}

igMetaObject *igColorAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igColorAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igColorAttr::retrieveVTablePointer()
{
    igColorAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igColorAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igColorAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igColorAttr",
        sizeof(igColorAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igColorAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_color", "_colorPacked" };
    static igMetaField **enumStorage[] = { &k_color, &k_colorPacked };
    static int offsets[] = { 12, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));
        metaField->_invarianceFunction = igColorAttr::colorChanged;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
