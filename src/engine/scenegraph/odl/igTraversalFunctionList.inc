namespace Gap {
namespace Sg {

igTraversalFunctionList *igTraversalFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTraversalFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igTraversalFunctionList::_Meta;

igMetaObject *igTraversalFunctionList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTraversalFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTraversalFunctionList::retrieveVTablePointer()
{
    igTraversalFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTraversalFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTraversalFunctionList::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igTraversalFunctionList",
        sizeof(igTraversalFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
