namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlMSGBOX::_Meta;

igMetaObject *beModelCtrlMSGBOX::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlMSGBOX::retrieveVTablePointer()
{
    beModelCtrlMSGBOX temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlMSGBOX::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlMSGBOX::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlMSGBOX",
        sizeof(beModelCtrlMSGBOX),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

