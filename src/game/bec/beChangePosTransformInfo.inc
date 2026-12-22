namespace Gap {
namespace Bec {

igMetaObject *beChangePosTransformInfo::_Meta;

igMetaObject *beChangePosTransformInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beChangePosTransformInfo::retrieveVTablePointer()
{
    beChangePosTransformInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beChangePosTransformInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beChangePosTransformInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beChangePosTransformInfo",
        sizeof(beChangePosTransformInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

