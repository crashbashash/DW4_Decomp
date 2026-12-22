namespace Gap {
namespace Viewer {

igMetaObject *igStatisticsItemList::_Meta;

igMetaObject *igStatisticsItemList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStatisticsItemList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStatisticsItemList::retrieveVTablePointer()
{
    igStatisticsItemList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStatisticsItemList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStatisticsItemList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStatisticsItem::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igStatisticsItemList",
        sizeof(igStatisticsItemList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

