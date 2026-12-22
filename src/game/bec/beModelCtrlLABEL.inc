namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlLABEL::_Meta;

igMetaObject *beModelCtrlLABEL::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlLABEL::retrieveVTablePointer()
{
    beModelCtrlLABEL temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlLABEL::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlLABEL::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlLABEL",
        sizeof(beModelCtrlLABEL),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

