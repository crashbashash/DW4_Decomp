namespace Gap {
namespace Opt {

igMetaObject *igListenerList::_Meta;

igMetaObject *igListenerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igListenerList::retrieveVTablePointer()
{
    igListenerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igListenerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igListenerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igListenerBase::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igListenerList",
        sizeof(igListenerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
