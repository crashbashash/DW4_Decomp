namespace Gap {
namespace Gui {

igMetaObject *igRendererOrderedList::_Meta;

igRendererOrderedList *igRendererOrderedList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRendererOrderedList *)_Meta->createInstance(pool);
}

igMetaObject *igRendererOrderedList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRendererOrderedList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRendererOrderedList::retrieveVTablePointer()
{
    igRendererOrderedList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRendererOrderedList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRendererOrderedList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRenderer::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDependencyOrderedList::arkRegisterInternal,
        igDependencyOrderedList::getClassMeta,
        getClassMetaSafe,
        "igRendererOrderedList",
        sizeof(igRendererOrderedList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
