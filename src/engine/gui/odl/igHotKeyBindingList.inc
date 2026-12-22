namespace Gap {
namespace Gui {

igMetaObject *igHotKeyBindingList::_Meta;

igMetaObject *igHotKeyBindingList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igHotKeyBindingList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igHotKeyBindingList::retrieveVTablePointer()
{
    igHotKeyBindingList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igHotKeyBindingList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igHotKeyBindingList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igHotKeyBinding::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igHotKeyBindingList",
        sizeof(igHotKeyBindingList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
