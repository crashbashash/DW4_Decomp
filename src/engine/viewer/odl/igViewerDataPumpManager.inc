namespace Gap {
namespace Viewer {

igMetaObject *igViewerDataPumpManager::_Meta;
igMetaField *igViewerDataPumpManager::k_name;
igMetaField *igViewerDataPumpManager::k_dataPumpManager;

igViewerDataPumpManager *igViewerDataPumpManager::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igViewerDataPumpManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igViewerDataPumpManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerDataPumpManager::retrieveVTablePointer()
{
    igViewerDataPumpManager temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igViewerDataPumpManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igViewerDataPumpManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Utils::igDataPumpManager::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInfoManager::arkRegisterInternal,
        Gap::Insight::igInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igViewerDataPumpManager",
        sizeof(igViewerDataPumpManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerDataPumpManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataPumpManager" };
    static igMetaField **enumStorage[] = { &k_dataPumpManager };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("Viewer data pump manager");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Utils::igDataPumpManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

