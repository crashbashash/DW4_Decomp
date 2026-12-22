namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlJUMP::_Meta;

igMetaObject *beModelCtrlJUMP::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlJUMP::retrieveVTablePointer()
{
    beModelCtrlJUMP temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlJUMP::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlJUMP::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlJUMP",
        sizeof(beModelCtrlJUMP),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

