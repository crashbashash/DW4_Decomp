namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn::_Meta;
igMetaField *beModelCtrlInfoRideOn::k_modelName;
igMetaField *beModelCtrlInfoRideOn::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn::k_modelNode;
igMetaField *beModelCtrlInfoRideOn::k_oldMatrix;

beModelCtrlInfoRideOn *beModelCtrlInfoRideOn::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlInfoRideOn::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlInfoRideOn::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoRideOn::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoRideOn::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlNode2::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoRideOn",
        sizeof(beModelCtrlInfoRideOn),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlInfoRideOn::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_modelName", "_modelRamNo", "_modelNode", "_oldMatrix" };
    static igMetaField **enumStorage[] = { &k_modelName, &k_modelRamNo, &k_modelNode, &k_oldMatrix };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beModelCtrlNode2::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

