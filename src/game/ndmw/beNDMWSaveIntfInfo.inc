namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveIntfInfo::_Meta;

igMetaObject *beNDMWSaveIntfInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveIntfInfo::retrieveVTablePointer()
{
    beNDMWSaveIntfInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWSaveIntfInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWSaveIntfInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWSaveIntfInfo",
        sizeof(beNDMWSaveIntfInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

