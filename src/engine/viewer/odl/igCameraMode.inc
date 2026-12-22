namespace Gap {
namespace Viewer {

igMetaObject *igCameraMode::_Meta;
igMetaField *igCameraMode::k_cameraPath;
igMetaField *igCameraMode::k_camera;

igCameraMode *igCameraMode::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCameraMode *)_Meta->createInstance(pool);
}

igMetaObject *igCameraMode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCameraMode::retrieveVTablePointer()
{
    igCameraMode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCameraMode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCameraMode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGraphPath::arkRegister, igCamera::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igViewMode::arkRegisterInternal,
        igViewMode::getClassMeta,
        getClassMetaSafe,
        "igCameraMode",
        sizeof(igCameraMode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCameraMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_cameraPath", "_camera" };
    static igMetaField **enumStorage[] = { &k_cameraPath, &k_camera };
    static int offsets[] = { 76, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGraphPath::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCamera::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

