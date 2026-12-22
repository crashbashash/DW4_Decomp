namespace Gap {
namespace Insight {

igMetaObject *igSerialScheduler::_Meta;
igMetaField *igSerialScheduler::k_managerList;
igMetaField *igSerialScheduler::k_cachedManagerList;

igMetaObject *igSerialScheduler::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSerialScheduler::retrieveVTablePointer()
{
    igSerialScheduler temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSerialScheduler::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSerialScheduler::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInfoManagerOrderedList::arkRegister, igInfoManagerList::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInsightScheduler::arkRegisterInternal,
        igInsightScheduler::getClassMeta,
        getClassMetaSafe,
        "igSerialScheduler",
        sizeof(igSerialScheduler),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSerialScheduler::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_managerList", "_cachedManagerList" };
    static igMetaField **enumStorage[] = { &k_managerList, &k_cachedManagerList };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInfoManagerOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igInfoManagerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
