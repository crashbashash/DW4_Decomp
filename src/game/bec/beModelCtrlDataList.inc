namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlDataList::_Meta;

igMetaObject *beModelCtrlDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlDataList::retrieveVTablePointer()
{
    beModelCtrlDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlDataList",
        sizeof(beModelCtrlDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

