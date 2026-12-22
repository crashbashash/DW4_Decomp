namespace Gap {
namespace Bec {

igMetaObject *beActionStarterInfoRam::_Meta;

igMetaObject *beActionStarterInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarterInfoRam::retrieveVTablePointer()
{
    beActionStarterInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beActionStarterInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beActionStarterInfoRam::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beActionStarterInfoRam",
        sizeof(beActionStarterInfoRam),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

