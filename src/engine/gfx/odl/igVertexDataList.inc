namespace Gap {
namespace Gfx {

igMetaObject *igVertexDataList::_Meta;

igVertexDataList *igVertexDataList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexDataList *)_Meta->createInstance(pool);
}

igMetaObject *igVertexDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVertexDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexDataList::retrieveVTablePointer()
{
    igVertexDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexData::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igVertexDataList",
        sizeof(igVertexDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
