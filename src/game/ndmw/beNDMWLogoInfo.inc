namespace Gap {
namespace Bec {

igMetaObject *beNDMWLogoInfo::_Meta;

igMetaObject *beNDMWLogoInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLogoInfo::retrieveVTablePointer()
{
    beNDMWLogoInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLogoInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLogoInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWLogoInfo",
        sizeof(beNDMWLogoInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

