namespace Gap {
namespace Utils {

igMetaObject *igDataPumpInfo::_Meta;
igMetaField *igDataPumpInfo::k_dataPumpList;

igDataPumpInfo *igDataPumpInfo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igDataPumpInfo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igDataPumpInfo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDataPumpInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataPumpInfo::retrieveVTablePointer()
{
    igDataPumpInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igDataPumpInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDataPumpInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Utils::igDataPumpList::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igInfo::arkRegisterInternal,
        Gap::Core::igInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDataPumpInfo",
        sizeof(igDataPumpInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDataPumpInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataPumpList" };
    static igMetaField **enumStorage[] = { &k_dataPumpList };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Utils::igDataPumpList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
