namespace Gap {
namespace Insight {

igMetaObject *igInfoManagerOrderedList::_Meta;

igMetaObject *igInfoManagerOrderedList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInfoManagerOrderedList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInfoManagerOrderedList::retrieveVTablePointer()
{
    igInfoManagerOrderedList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInfoManagerOrderedList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInfoManagerOrderedList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInfoManager::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDependencyOrderedList::arkRegisterInternal,
        igDependencyOrderedList::getClassMeta,
        getClassMetaSafe,
        "igInfoManagerOrderedList",
        sizeof(igInfoManagerOrderedList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
