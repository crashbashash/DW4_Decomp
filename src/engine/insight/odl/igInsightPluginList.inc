namespace Gap {
namespace Insight {

igMetaObject *igInsightPluginList::_Meta;

igMetaObject *igInsightPluginList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInsightPluginList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInsightPluginList::retrieveVTablePointer()
{
    igInsightPluginList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInsightPluginList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInsightPluginList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInsightPlugin::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igInsightPluginList",
        sizeof(igInsightPluginList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
