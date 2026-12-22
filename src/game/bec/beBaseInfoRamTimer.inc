namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoRamTimer::_Meta;
igMetaField *beBaseInfoRamTimer::k_timeScale;
igMetaField *beBaseInfoRamTimer::k_timeBias;
igMetaField *beBaseInfoRamTimer::k_endTime;
igMetaField *beBaseInfoRamTimer::k_svWorldTime;
igMetaField *beBaseInfoRamTimer::k_svBeforTime;
igMetaField *beBaseInfoRamTimer::k_keikaFrame;

beBaseInfoRamTimer *beBaseInfoRamTimer::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beBaseInfoRamTimer *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beBaseInfoRamTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBaseInfoRamTimer::retrieveVTablePointer()
{
    beBaseInfoRamTimer temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beBaseInfoRamTimer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beBaseInfoRamTimer::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beBaseInfoRamTimer",
        sizeof(beBaseInfoRamTimer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beBaseInfoRamTimer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_timeScale", "_timeBias", "_endTime", "_svWorldTime", "_svBeforTime", "_keikaFrame" };
    static igMetaField **enumStorage[] = { &k_timeScale, &k_timeBias, &k_endTime, &k_svWorldTime, &k_svBeforTime, &k_keikaFrame };
    static int offsets[] = { 16, 24, 32, 40, 48, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0.0f);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

