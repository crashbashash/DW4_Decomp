namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn4::_Meta;
igMetaField *beModelCtrlInfoRideOn4::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn4::k_oldPlayerPos;
igMetaField *beModelCtrlInfoRideOn4::k_vector;
igMetaField *beModelCtrlInfoRideOn4::k_scalar;
igMetaField *beModelCtrlInfoRideOn4::k_limitter;
igMetaField *beModelCtrlInfoRideOn4::k_isFirst;

beModelCtrlInfoRideOn4 *beModelCtrlInfoRideOn4::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn4 *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlInfoRideOn4::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn4::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn4 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoRideOn4::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoRideOn4::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlInfoRideOn::arkRegisterInternal,
        beModelCtrlInfoRideOn::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoRideOn4",
        sizeof(beModelCtrlInfoRideOn4),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

void beModelCtrlInfoRideOn4::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_oldPlayerPos", "_vector", "_scalar", "_limitter", "_isFirst" };
    static igMetaField **enumStorage[] = { &k_oldPlayerPos, &k_vector, &k_scalar, &k_limitter, &k_isFirst };
    static int offsets[] = { 84, 96, 108, 112, 116 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_modelRamNo");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(104);
        metaField->_externalEnumStorage = &k_modelRamNo;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

