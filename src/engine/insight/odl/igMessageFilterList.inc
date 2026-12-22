namespace Gap {
namespace Insight {

igMetaObject *igMessageFilterList::_Meta;

igMetaObject *igMessageFilterList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessageFilterList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageFilterList::retrieveVTablePointer()
{
    igMessageFilterList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageFilterList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageFilterList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMessageFilter::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMessageFilterList",
        sizeof(igMessageFilterList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
