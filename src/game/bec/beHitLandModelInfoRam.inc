namespace Gap {
namespace Bec {

igMetaObject *beHitLandModelInfoRam::_Meta;

igMetaObject *beHitLandModelInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModelInfoRam::retrieveVTablePointer()
{
    beHitLandModelInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandModelInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandModelInfoRam::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beHitLandModelInfoRam",
        sizeof(beHitLandModelInfoRam),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

