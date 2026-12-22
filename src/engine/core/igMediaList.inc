namespace Gap {
namespace Core {

igMetaObject *igMediaList::_Meta;

igMediaList *igMediaList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMediaList *)_Meta->createInstance(pool);
}

igMetaObject *igMediaList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMediaList::retrieveVTablePointer()
{
    igMediaList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMediaList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMediaList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMedia::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMediaList",
        sizeof(igMediaList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

