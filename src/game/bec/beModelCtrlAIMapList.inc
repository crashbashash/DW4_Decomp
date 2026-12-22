namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlAIMapList::_Meta;

igMetaObject *beModelCtrlAIMapList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlAIMapList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlAIMapList::retrieveVTablePointer()
{
    beModelCtrlAIMapList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlAIMapList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlAIMapList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlAIMap::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlAIMapList",
        sizeof(beModelCtrlAIMapList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

