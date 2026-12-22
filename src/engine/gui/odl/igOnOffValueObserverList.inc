namespace Gap {
namespace Gui {

igMetaObject *igOnOffValueObserverList::_Meta;

igMetaObject *igOnOffValueObserverList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igOnOffValueObserverList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOnOffValueObserverList::retrieveVTablePointer()
{
    igOnOffValueObserverList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOnOffValueObserverList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOnOffValueObserverList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igOnOffValueObserver::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igOnOffValueObserverList",
        sizeof(igOnOffValueObserverList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
