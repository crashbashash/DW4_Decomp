namespace Gap {
namespace Gui {

igMetaObject *igGuiComponentList::_Meta;

igMetaObject *igGuiComponentList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiComponentList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiComponentList::retrieveVTablePointer()
{
    igGuiComponentList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiComponentList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiComponentList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponent::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igGuiComponentList",
        sizeof(igGuiComponentList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
