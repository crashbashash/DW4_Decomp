namespace Gap {
namespace Bec {

igMetaEnum *beCameraCtrl::MsgAction_Meta;

igMetaEnum *beCameraCtrl::getMsgActionMetaEnum()
{
    static const char *names[] = { "SHOWPOLYGON", "HIDEPOLYGON", "GETPOSITION", "ENABLE", "DISABLE", "SETBOXCAMERA", "SETDEMOCAMERA", "GETDEMONAME", "ISDEMOCAMERA", "SHAKE", "ONFREEZE", "OFFREEZE", "DBGZOOMCLEAR", "DBGZOOMIN", "DBGZOOMOUT" };
    static int values[] = { SHOWPOLYGON, HIDEPOLYGON, GETPOSITION, ENABLE, DISABLE, SETBOXCAMERA, SETDEMOCAMERA, GETDEMONAME, ISDEMOCAMERA, SHAKE, ONFREEZE, OFFREEZE, DBGZOOMCLEAR, DBGZOOMIN, DBGZOOMOUT };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 15);
    return MsgAction_Meta;
}

igMetaObject *beCameraCtrl::_Meta;
igMetaField *beCameraCtrl::k_viewerMang;
igMetaField *beCameraCtrl::k_viewerPara;
igMetaField *beCameraCtrl::k_cameraMode;
igMetaField *beCameraCtrl::k_avgPos;
igMetaField *beCameraCtrl::k_savePos;
igMetaField *beCameraCtrl::k_isPosChange;
igMetaField *beCameraCtrl::k_cameraNowFrame;
igMetaField *beCameraCtrl::k_cameraNow;
igMetaField *beCameraCtrl::k_cameraOld;
igMetaField *beCameraCtrl::k_eyeMatrix;
igMetaField *beCameraCtrl::k_intMatrix;
igMetaField *beCameraCtrl::k_debugZoom;
igMetaField *beCameraCtrl::k_isFirst;

beCameraCtrl *beCameraCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beCameraCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beCameraCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCameraCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCameraCtrl::retrieveVTablePointer()
{
    beCameraCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beCameraCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCameraCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Viewer::igViewerSceneInfoManager::arkRegister, Gap::Viewer::igViewerParameters::arkRegister, Gap::Bec::beCameraMode::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCameraCtrl",
        sizeof(beCameraCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCameraCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_viewerMang", "_viewerPara", "_cameraMode", "_avgPos", "_savePos", "_isPosChange", "_cameraNowFrame", "_cameraNow", "_cameraOld", "_eyeMatrix", "_intMatrix", "_debugZoom", "_isFirst" };
    static igMetaField **enumStorage[] = { &k_viewerMang, &k_viewerPara, &k_cameraMode, &k_avgPos, &k_savePos, &k_isPosChange, &k_cameraNowFrame, &k_cameraNow, &k_cameraOld, &k_eyeMatrix, &k_intMatrix, &k_debugZoom, &k_isFirst };
    static int offsets[] = { 32, 36, 40, 44, 56, 68, 72, 76, 80, 84, 148, 212, 216 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Viewer::igViewerSceneInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Viewer::igViewerParameters::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beCameraMode::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->setDefault(1.0f);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

