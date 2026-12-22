namespace Gap {
namespace Bec {

igMetaObject *beNDMWTitle2Info::_Meta;

igMetaObject *beNDMWTitle2Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWTitle2Info::retrieveVTablePointer()
{
    beNDMWTitle2Info temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWTitle2Info::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWTitle2Info::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWTitle2Info",
        sizeof(beNDMWTitle2Info),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

