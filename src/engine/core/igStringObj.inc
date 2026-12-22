namespace Gap {
namespace Core {

igMetaObject *igStringObj::_Meta;
igMetaField *igStringObj::k_buffer;
igMetaField *igStringObj::k_length;

igStringObj *igStringObj::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStringObj *)_Meta->createInstance(pool);
}

igMetaObject *igStringObj::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStringObj::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringObj::retrieveVTablePointer()
{
    igStringObj temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStringObj::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStringObj::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igStringObj",
        sizeof(igStringObj),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igStringObj::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_buffer", "_length" };
    static igMetaField **enumStorage[] = { &k_buffer, &k_length };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

