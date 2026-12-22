namespace Gap {
namespace Bec {

igMetaObject *beLayerInfoRam::_Meta;

igMetaObject *beLayerInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLayerInfoRam::retrieveVTablePointer()
{
    beLayerInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLayerInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLayerInfoRam::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beLayerInfoRam",
        sizeof(beLayerInfoRam),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

