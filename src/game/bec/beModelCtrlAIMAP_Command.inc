namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlAIMAP::_Meta;

igMetaObject *beModelCtrlAIMAP::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlAIMAP::retrieveVTablePointer()
{
    beModelCtrlAIMAP temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlAIMAP::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlAIMAP::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlAIMAP",
        sizeof(beModelCtrlAIMAP),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

