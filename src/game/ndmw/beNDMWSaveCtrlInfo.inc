namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveCtrlInfo::_Meta;

igMetaObject *beNDMWSaveCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveCtrlInfo::retrieveVTablePointer()
{
    beNDMWSaveCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWSaveCtrlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWSaveCtrlInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWSaveCtrlInfo",
        sizeof(beNDMWSaveCtrlInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

