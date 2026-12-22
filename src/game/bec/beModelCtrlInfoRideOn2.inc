namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn2::_Meta;
igMetaField *beModelCtrlInfoRideOn2::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn2::k_vector;

beModelCtrlInfoRideOn2 *beModelCtrlInfoRideOn2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn2 *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlInfoRideOn2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn2::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoRideOn2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoRideOn2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlInfoRideOn::arkRegisterInternal,
        beModelCtrlInfoRideOn::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoRideOn2",
        sizeof(beModelCtrlInfoRideOn2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoRideOn2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_vector" };
    static igMetaField **enumStorage[] = { &k_vector };
    static int offsets[] = { 84 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_modelRamNo");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(102);
        metaField->_externalEnumStorage = &k_modelRamNo;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

