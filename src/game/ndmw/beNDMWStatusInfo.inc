namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusInfo::_Meta;

igMetaObject *beNDMWStatusInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusInfo::retrieveVTablePointer()
{
    beNDMWStatusInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusInfo",
        sizeof(beNDMWStatusInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

