namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoList::_Meta;

igMetaObject *beModelCtrlInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoList::retrieveVTablePointer()
{
    beModelCtrlInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoList",
        sizeof(beModelCtrlInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

