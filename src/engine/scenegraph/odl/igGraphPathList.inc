namespace Gap {
namespace Sg {

igGraphPathList *igGraphPathList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGraphPathList *)_Meta->createInstance(pool);
}

igMetaObject *igGraphPathList::_Meta;

igMetaObject *igGraphPathList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGraphPathList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGraphPathList::retrieveVTablePointer()
{
    igGraphPathList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGraphPathList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGraphPathList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGraphPath::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igGraphPathList",
        sizeof(igGraphPathList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
