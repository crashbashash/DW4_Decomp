namespace Gap {
namespace Bec {

igMetaObject *beSelectCtrlInfo::_Meta;

igMetaObject *beSelectCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSelectCtrlInfo::retrieveVTablePointer()
{
    beSelectCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSelectCtrlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSelectCtrlInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beSelectCtrlInfo",
        sizeof(beSelectCtrlInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

