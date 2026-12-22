namespace Gap {
namespace Math {

igMetaObject *igContainsRayFunctionList::_Meta;

igContainsRayFunctionList *igContainsRayFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igContainsRayFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igContainsRayFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContainsRayFunctionList::retrieveVTablePointer()
{
    igContainsRayFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContainsRayFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContainsRayFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igContainsRayFunctionList",
        sizeof(igContainsRayFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
