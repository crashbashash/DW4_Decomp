namespace Gap {
namespace Bec {

igMetaObject *beNDMWStageCtlInfoRam::_Meta;

igMetaObject *beNDMWStageCtlInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStageCtlInfoRam::retrieveVTablePointer()
{
    beNDMWStageCtlInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStageCtlInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStageCtlInfoRam::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beNDMWStageCtlInfoRam",
        sizeof(beNDMWStageCtlInfoRam),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

