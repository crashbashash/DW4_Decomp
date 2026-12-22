namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlCTRL::_Meta;

igMetaObject *beModelCtrlCTRL::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlCTRL::retrieveVTablePointer()
{
    beModelCtrlCTRL temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlCTRL::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlCTRL::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlCTRL",
        sizeof(beModelCtrlCTRL),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

