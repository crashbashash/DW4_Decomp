namespace Gap {
namespace Gui {

igMetaObject *igNonRefCountedViewList::_Meta;

igMetaObject *igNonRefCountedViewList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNonRefCountedViewList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedViewList::retrieveVTablePointer()
{
    igNonRefCountedViewList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedViewList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedViewList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igView::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedViewList",
        sizeof(igNonRefCountedViewList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
