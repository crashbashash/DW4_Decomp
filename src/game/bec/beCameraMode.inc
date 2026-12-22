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

beCameraMode *beCameraMode::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beCameraMode *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beCameraMode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCameraMode::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCameraMode::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igGraphPath::arkRegister, Gap::Sg::igCamera::arkRegister, Gap::Insight::igInsightCore::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Viewer::igViewMode::arkRegisterInternal,
        Gap::Viewer::igViewMode::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCameraMode",
        sizeof(beCameraMode),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCameraMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_cameraPath", "_camera", "_insight", "_svWorldTimeL", "_nowTimeL", "_timeLength", "_isEnd", "_isFreeze" };
    static igMetaField **enumStorage[] = { &k_cameraPath, &k_camera, &k_insight, &k_svWorldTimeL, &k_nowTimeL, &k_timeLength, &k_isEnd, &k_isFreeze };
    static int offsets[] = { 76, 80, 84, 88, 96, 104, 112, 113 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igGraphPath::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Sg::igCamera::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Insight::igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

