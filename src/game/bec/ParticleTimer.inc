namespace Gap {
namespace Bec {

igMetaObject *ParticleTimer::_Meta;
igMetaField *ParticleTimer::k_timeRunning;
igMetaField *ParticleTimer::k_timeBias;
igMetaField *ParticleTimer::k_time;

igMetaObject *ParticleTimer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *ParticleTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *ParticleTimer::retrieveVTablePointer()
{
    ParticleTimer temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void ParticleTimer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *ParticleTimer::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGeometry::arkRegisterInternal,
        Gap::Sg::igGeometry::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "ParticleTimer",
        sizeof(ParticleTimer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::Bec::ParticleTimer::arkRegisterUser,
        0
    );
}

void ParticleTimer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_timeRunning", "_timeBias", "_time" };
    static igMetaField **enumStorage[] = { &k_timeRunning, &k_timeBias, &k_time };
    static int offsets[] = { 44, 48, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void ParticleTimer::arkRegisterUser()
{
    userRegister();
}
}
}

