namespace Gap {
namespace Gui {

igMetaObject *igViewList::_Meta;

igMetaObject *igViewList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewList::retrieveVTablePointer()
{
    igViewList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igView::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igViewList",
        sizeof(igViewList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
