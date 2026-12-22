namespace Gap {
namespace Opt {

igMetaObject *igOptConfiguration::_Meta;

igMetaObject *igOptConfiguration::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igOptConfiguration::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOptConfiguration::retrieveVTablePointer()
{
    igOptConfiguration temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOptConfiguration::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOptConfiguration::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igOptConfiguration",
        sizeof(igOptConfiguration),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
