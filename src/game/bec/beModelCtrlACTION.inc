namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlACTION::_Meta;

igMetaObject *beModelCtrlACTION::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlACTION::retrieveVTablePointer()
{
    beModelCtrlACTION temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlACTION::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlACTION::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlACTION",
        sizeof(beModelCtrlACTION),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

