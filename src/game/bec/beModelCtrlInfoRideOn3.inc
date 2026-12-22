namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn3::_Meta;
igMetaField *beModelCtrlInfoRideOn3::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn3::k_worldPosition;
igMetaField *beModelCtrlInfoRideOn3::k_minSpeed;
igMetaField *beModelCtrlInfoRideOn3::k_maxSpeed;
igMetaField *beModelCtrlInfoRideOn3::k_minKyori;
igMetaField *beModelCtrlInfoRideOn3::k_maxKyori;

beModelCtrlInfoRideOn3 *beModelCtrlInfoRideOn3::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn3 *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlInfoRideOn3::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn3::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn3 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoRideOn3::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoRideOn3::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlInfoRideOn::arkRegisterInternal,
        beModelCtrlInfoRideOn::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoRideOn3",
        sizeof(beModelCtrlInfoRideOn3),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoRideOn3::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_worldPosition", "_minSpeed", "_maxSpeed", "_minKyori", "_maxKyori" };
    static igMetaField **enumStorage[] = { &k_worldPosition, &k_minSpeed, &k_maxSpeed, &k_minKyori, &k_maxKyori };
    static int offsets[] = { 84, 96, 100, 104, 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_modelRamNo");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(103);
        metaField->_externalEnumStorage = &k_modelRamNo;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

