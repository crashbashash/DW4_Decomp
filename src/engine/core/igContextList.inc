namespace Gap {
namespace Core {

igMetaObject *igContextList::_Meta;

igContextList *igContextList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igContextList *)_Meta->createInstance(pool);
}

igMetaObject *igContextList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContextList::retrieveVTablePointer()
{
    igContextList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContextList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContextList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igContext::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igContextList",
        sizeof(igContextList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

