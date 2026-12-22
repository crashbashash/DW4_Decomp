namespace Gap {
namespace Gui {

igMetaObject *igEventReceiverOrderedList::_Meta;

igMetaObject *igEventReceiverOrderedList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEventReceiverOrderedList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEventReceiverOrderedList::retrieveVTablePointer()
{
    igEventReceiverOrderedList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEventReceiverOrderedList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEventReceiverOrderedList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventReceiver::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDependencyOrderedList::arkRegisterInternal,
        igDependencyOrderedList::getClassMeta,
        getClassMetaSafe,
        "igEventReceiverOrderedList",
        sizeof(igEventReceiverOrderedList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
