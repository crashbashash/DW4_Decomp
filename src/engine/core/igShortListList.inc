namespace Gap {
namespace Core {

igMetaObject *igShortListList::_Meta;

igShortListList *igShortListList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igShortListList *)_Meta->createInstance(pool);
}

igMetaObject *igShortListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igShortListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShortListList::retrieveVTablePointer()
{
    igShortListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShortListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShortListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igShortList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igShortListList",
        sizeof(igShortListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

