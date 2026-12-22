namespace Gap {
namespace Bec {

igMetaObject *beCriHandle::_Meta;
igMetaField *beCriHandle::k_audio;
igMetaField *beCriHandle::k_volume;
igMetaField *beCriHandle::k_playID;
igMetaField *beCriHandle::k_type;
igMetaField *beCriHandle::k_priority;

beCriHandle *beCriHandle::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beCriHandle *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beCriHandle::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCriHandle::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriHandle::retrieveVTablePointer()
{
    beCriHandle temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCriHandle::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCriHandle::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { beCriAudio_EnsureRegistered, Gap::Bec::beCriVolume::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCriHandle",
        sizeof(beCriHandle),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCriHandle::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_audio", "_volume", "_playID", "_type", "_priority" };
    static igMetaField **enumStorage[] = { &k_audio, &k_volume, &k_playID, &k_type, &k_priority };
    static int offsets[] = { 12, 16, 24, 32, 34 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)beCriAudio_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beCriVolume::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

