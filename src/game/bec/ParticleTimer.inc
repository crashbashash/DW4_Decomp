namespace Gap {
namespace Bec {

igMetaObject *ParticleTimer::_Meta;
igMetaField *ParticleTimer::k_timeRunning;
igMetaField *ParticleTimer::k_timeBias;
igMetaField *ParticleTimer::k_time;

igMetaObject *ParticleTimer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void ParticleTimer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *ParticleTimer::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGeometry::arkRegisterInternal,
        igGeometry::getClassMeta,
        getClassMetaSafe,
        "ParticleTimer",
        sizeof(ParticleTimer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        ParticleTimer::arkRegisterUser,
        0
    );
}

void ParticleTimer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_timeRunning", "_timeBias", "_time" };
    static igMetaField **enumStorage[] = { &k_timeRunning, &k_timeBias, &k_time };
    static int offsets[] = { 44, 48, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void ParticleTimer::arkRegisterUser()
{
    userRegister();
}
}
}

