namespace Gap {
namespace Gui {

igMetaObject *igFieldChangeViewList::_Meta;

igMetaObject *igFieldChangeViewList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFieldChangeViewList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFieldChangeViewList::retrieveVTablePointer()
{
    igFieldChangeViewList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFieldChangeViewList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFieldChangeViewList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFieldChangeView::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igFieldChangeViewList",
        sizeof(igFieldChangeViewList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
