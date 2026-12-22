namespace Gap {
namespace Bec {

igMetaObject *beWaterPlainInfo::_Meta;

igMetaObject *beWaterPlainInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterPlainInfo::retrieveVTablePointer()
{
    beWaterPlainInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWaterPlainInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWaterPlainInfo::arkRegisterInternal()
{
    _libBec_Init();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beWaterPlainInfo",
        sizeof(beWaterPlainInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
