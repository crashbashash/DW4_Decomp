namespace Gap {
namespace Gfx {

igMetaObject *igVisualContextList::_Meta;

igVisualContextList *igVisualContextList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVisualContextList *)_Meta->createInstance(pool);
}

igMetaObject *igVisualContextList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVisualContextList::retrieveVTablePointer()
{
    igVisualContextList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVisualContextList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVisualContextList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igVisualContextList",
        sizeof(igVisualContextList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
