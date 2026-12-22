namespace Gap {
namespace Utils {

igMetaObject *igDataPumpInterface::_Meta;

igMetaObject *igDataPumpInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDataPumpInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igDataPumpInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDataPumpInterface::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDataPumpInterface",
        sizeof(igDataPumpInterface),
        0,
        0,
        0,
        0
    );
}
}
}
