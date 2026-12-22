namespace Gap {
namespace Bec {

igMetaObject *beCameraMode::_Meta;
igMetaField *beCameraMode::k_cameraPath;
igMetaField *beCameraMode::k_camera;
igMetaField *beCameraMode::k_insight;
igMetaField *beCameraMode::k_svWorldTimeL;
igMetaField *beCameraMode::k_nowTimeL;
igMetaField *beCameraMode::k_timeLength;
igMetaField *beCameraMode::k_isEnd;
igMetaField *beCameraMode::k_isFreeze;

beCameraMode *beCameraMode::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beCameraMode *)_Meta->createInstance(pool);
}

igMetaObject *beCameraMode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCameraMode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCameraMode::retrieveVTablePointer()
{
    beCameraMode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCameraMode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCameraMode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGraphPath::arkRegister, igCamera::arkRegister, igInsightCore::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igViewMode::arkRegisterInternal,
        igViewMode::getClassMeta,
        getClassMetaSafe,
        "beCameraMode",
        sizeof(beCameraMode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCameraMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_cameraPath", "_camera", "_insight", "_svWorldTimeL", "_nowTimeL", "_timeLength", "_isEnd", "_isFreeze" };
    static igMetaField **enumStorage[] = { &k_cameraPath, &k_camera, &k_insight, &k_svWorldTimeL, &k_nowTimeL, &k_timeLength, &k_isEnd, &k_isFreeze };
    static int offsets[] = { 76, 80, 84, 88, 96, 104, 112, 113 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGraphPath::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCamera::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

