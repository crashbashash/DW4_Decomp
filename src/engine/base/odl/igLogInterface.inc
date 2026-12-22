namespace Gap {
namespace Opt {

igMetaObject *igLogInterface::_Meta;
igMetaField *igLogInterface::k_verbose;

igMetaObject *igLogInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLogInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLogInterface::retrieveVTablePointer()
{
    igLogInterface temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLogInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLogInterface::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterface::arkRegisterInternal,
        igInterface::getClassMeta,
        getClassMetaSafe,
        "igLogInterface",
        sizeof(igLogInterface),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLogInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_verbose" };
    static igMetaField **enumStorage[] = { &k_verbose };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
