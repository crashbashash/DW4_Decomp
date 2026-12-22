namespace Gap {
namespace Core {

igMetaObject *igNamedObject::_Meta;
igMetaField *igNamedObject::k_name;

igNamedObject *igNamedObject::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igNamedObject *)_Meta->createInstance(pool);
}

igMetaObject *igNamedObject::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNamedObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNamedObject::retrieveVTablePointer()
{
    igNamedObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNamedObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNamedObject::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igNamedObject",
        sizeof(igNamedObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igNamedObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_name" };
    static igMetaField **enumStorage[] = { &k_name };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

