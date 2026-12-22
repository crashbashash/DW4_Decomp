namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlSearchList::_Meta;

igMetaObject *beMatCtrlSearchList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMatCtrlSearchList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlSearchList::retrieveVTablePointer()
{
    beMatCtrlSearchList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMatCtrlSearchList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMatCtrlSearchList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMatCtrlSearch::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMatCtrlSearchList",
        sizeof(beMatCtrlSearchList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

