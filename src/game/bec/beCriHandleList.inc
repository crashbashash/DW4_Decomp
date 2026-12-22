namespace Gap {
namespace Bec {

igMetaObject *beCriHandleList::_Meta;

igMetaObject *beCriHandleList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCriHandleList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriHandleList::retrieveVTablePointer()
{
    beCriHandleList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriHandleList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriHandleList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beCriHandle::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beCriHandleList",
        sizeof(beCriHandleList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

