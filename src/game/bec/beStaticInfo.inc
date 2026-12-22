namespace Gap {
namespace Bec {

igMetaObject *beStaticInfo::_Meta;

igMetaObject *beStaticInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beStaticInfo::retrieveVTablePointer()
{
    beStaticInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beStaticInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beStaticInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beStaticInfo",
        sizeof(beStaticInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

