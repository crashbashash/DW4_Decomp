namespace Gap {
namespace Insight {

igMetaObject *igInfoManagerList::_Meta;

igMetaObject *igInfoManagerList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInfoManagerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInfoManagerList::retrieveVTablePointer()
{
    igInfoManagerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInfoManagerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInfoManagerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInfoManager::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igInfoManagerList",
        sizeof(igInfoManagerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
