namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlWCHECK::_Meta;

igMetaObject *beModelCtrlWCHECK::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlWCHECK::retrieveVTablePointer()
{
    beModelCtrlWCHECK temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlWCHECK::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlWCHECK::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlWCHECK",
        sizeof(beModelCtrlWCHECK),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

