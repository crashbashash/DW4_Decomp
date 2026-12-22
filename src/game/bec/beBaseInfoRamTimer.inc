namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoRamTimer::_Meta;
igMetaField *beBaseInfoRamTimer::k_timeScale;
igMetaField *beBaseInfoRamTimer::k_timeBias;
igMetaField *beBaseInfoRamTimer::k_endTime;
igMetaField *beBaseInfoRamTimer::k_svWorldTime;
igMetaField *beBaseInfoRamTimer::k_svBeforTime;
igMetaField *beBaseInfoRamTimer::k_keikaFrame;

beBaseInfoRamTimer *beBaseInfoRamTimer::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beBaseInfoRamTimer *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBaseInfoRamTimer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoRamTimer::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoRamTimer",
        sizeof(beBaseInfoRamTimer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beBaseInfoRamTimer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_timeScale", "_timeBias", "_endTime", "_svWorldTime", "_svBeforTime", "_keikaFrame" };
    static igMetaField **enumStorage[] = { &k_timeScale, &k_timeBias, &k_endTime, &k_svWorldTime, &k_svBeforTime, &k_keikaFrame };
    static int offsets[] = { 16, 24, 32, 40, 48, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

