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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igSerialScheduler::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igSerialScheduler::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Insight::igInfoManagerOrderedList::arkRegister, Gap::Insight::igInfoManagerList::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInsightScheduler::arkRegisterInternal,
        Gap::Insight::igInsightScheduler::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igSerialScheduler",
        sizeof(igSerialScheduler),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSerialScheduler::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_managerList", "_cachedManagerList" };
    static igMetaField **enumStorage[] = { &k_managerList, &k_cachedManagerList };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Insight::igInfoManagerOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Insight::igInfoManagerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
