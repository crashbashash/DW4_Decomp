namespace Gap {
namespace Sg {

igCamera *igCamera::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCamera *)_Meta->createInstance(pool);
}

igMetaObject *igCamera::_Meta;
igMetaField *igCamera::k_cameraType;
igMetaField *igCamera::k_horizontalFieldOfView;
igMetaField *igCamera::k_nearPlane;
igMetaField *igCamera::k_farPlane;
igMetaField *igCamera::k_deadfield1;
igMetaField *igCamera::k_deadfield2;
igMetaField *igCamera::k_deadfield3;

igMetaObject *igCamera::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCamera::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCamera::retrieveVTablePointer()
{
    igCamera temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCamera::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCamera::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNode::arkRegisterInternal,
        igNode::getClassMeta,
        getClassMetaSafe,
        "igCamera",
        sizeof(igCamera),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCamera::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_cameraType", "_horizontalFieldOfView", "_nearPlane", "_farPlane", "_deadfield1", "_deadfield2", "_deadfield3" };
    static igMetaField **enumStorage[] = { &k_cameraType, &k_horizontalFieldOfView, &k_nearPlane, &k_farPlane, &k_deadfield1, &k_deadfield2, &k_deadfield3 };
    static int offsets[] = { 28, 44, 48, 52, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igCamera::getCameraTypeMetaEnum;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(45.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

static const char *g_igCamera_cameraTypeNames[] = {
    "CameraPoint", "CameraTarget",
};

static int g_igCamera_cameraTypeValues[] = {
    0, 1,
};

namespace Gap {
namespace Sg {

igMetaEnum *igCamera::CameraType_Meta;

igMetaEnum *igCamera::getCameraTypeMetaEnum() {
    if (CameraType_Meta == 0) {
        CameraType_Meta = igMetaEnum::createMetaEnum("CameraType", g_igCamera_cameraTypeNames, g_igCamera_cameraTypeValues, 2);
    }
    return CameraType_Meta;
}
}
}
