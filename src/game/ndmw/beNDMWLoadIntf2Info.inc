namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2Info::_Meta;

igMetaObject *beNDMWLoadIntf2Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2Info::retrieveVTablePointer()
{
    beNDMWLoadIntf2Info temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2Info::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2Info::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2Info",
        sizeof(beNDMWLoadIntf2Info),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

