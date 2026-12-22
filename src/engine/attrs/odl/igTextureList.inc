namespace Gap {
namespace Attrs {

igMetaObject *igTextureList::_Meta;

igTextureList *igTextureList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureList *)_Meta->createInstance(pool);
}

igMetaObject *igTextureList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureList::retrieveVTablePointer()
{
    igTextureList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTextureAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igTextureList",
        sizeof(igTextureList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
