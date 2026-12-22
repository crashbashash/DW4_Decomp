namespace Gap {
namespace Insight {

igMetaObject *igFilterMessageDispatcher::_Meta;
igMetaField *igFilterMessageDispatcher::k_defaultFilters;
igMetaField *igFilterMessageDispatcher::k_filters;

igMetaObject *igFilterMessageDispatcher::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFilterMessageDispatcher::retrieveVTablePointer()
{
    igFilterMessageDispatcher temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFilterMessageDispatcher::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFilterMessageDispatcher::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMessageFilterList::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMessageDispatcher::arkRegisterInternal,
        igMessageDispatcher::getClassMeta,
        getClassMetaSafe,
        "igFilterMessageDispatcher",
        sizeof(igFilterMessageDispatcher),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFilterMessageDispatcher::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_defaultFilters", "_filters" };
    static igMetaField **enumStorage[] = { &k_defaultFilters, &k_filters };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMessageFilterList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMessageFilterList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
