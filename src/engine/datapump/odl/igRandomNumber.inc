namespace Gap {
namespace Utils {

igMetaObject *igRandomNumber::_Meta;

igMetaObject *igRandomNumber::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRandomNumber::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igRandomNumber::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRandomNumber::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRandomNumber",
        sizeof(igRandomNumber),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igRandomNumber::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igMersenneTwisterRandomNumber::getClassMetaSafe;
}
}
}
