namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateCollectionList::_Meta;

igCustomStateCollectionList *igCustomStateCollectionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCustomStateCollectionList *)_Meta->createInstance(pool);
}

igMetaObject *igCustomStateCollectionList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCustomStateCollectionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateCollectionList::retrieveVTablePointer()
{
    igCustomStateCollectionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCustomStateCollectionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCustomStateCollectionList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCustomStateCollection::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igCustomStateCollectionList",
        sizeof(igCustomStateCollectionList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
