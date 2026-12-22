namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlMoveObjectList::_Meta;

igMetaObject *beModelCtrlMoveObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlMoveObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlMoveObjectList::retrieveVTablePointer()
{
    beModelCtrlMoveObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlMoveObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlMoveObjectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlMoveObject::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlMoveObjectList",
        sizeof(beModelCtrlMoveObjectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

