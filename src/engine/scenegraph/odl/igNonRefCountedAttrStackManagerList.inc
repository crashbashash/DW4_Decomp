namespace Gap {
namespace Sg {

igNonRefCountedAttrStackManagerList *igNonRefCountedAttrStackManagerList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igNonRefCountedAttrStackManagerList *)_Meta->createInstance(pool);
}

igMetaObject *igNonRefCountedAttrStackManagerList::_Meta;

igMetaObject *igNonRefCountedAttrStackManagerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedAttrStackManagerList::retrieveVTablePointer()
{
    igNonRefCountedAttrStackManagerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedAttrStackManagerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedAttrStackManagerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrStackManager::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedAttrStackManagerList",
        sizeof(igNonRefCountedAttrStackManagerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
