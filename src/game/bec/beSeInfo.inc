namespace Gap {
namespace Bec {

igMetaObject *beSeInfo::_Meta;

igMetaObject *beSeInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSeInfo::retrieveVTablePointer()
{
    beSeInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSeInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSeInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beSeInfo",
        sizeof(beSeInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

