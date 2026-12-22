namespace Gap {
namespace Core {

igMetaObject *igPluginRepositoryList::_Meta;
igMetaEnum *igPluginRepository::LOCATION_TYPE_Meta;

igMetaObject *igPluginRepositoryList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPluginRepositoryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPluginRepositoryList::retrieveVTablePointer()
{
    igPluginRepositoryList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPluginRepositoryList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPluginRepositoryList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igPluginRepository::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPluginRepositoryList",
        sizeof(igPluginRepositoryList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

