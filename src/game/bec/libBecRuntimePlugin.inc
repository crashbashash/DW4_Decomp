namespace Gap {
namespace Bec {

igMetaObject *libBecRuntimePlugin::_Meta;
igMetaField *libBecRuntimePlugin::k_particleCtrl2;
igMetaField *libBecRuntimePlugin::k_luaManager;
igMetaField *libBecRuntimePlugin::k_matCtrl;
igMetaField *libBecRuntimePlugin::k_selectCtrl;
igMetaField *libBecRuntimePlugin::k_waterPlain;
igMetaField *libBecRuntimePlugin::k_action2;
igMetaField *libBecRuntimePlugin::k_meterCtrl;
igMetaField *libBecRuntimePlugin::k_targetObj;
igMetaField *libBecRuntimePlugin::k_weapon;
igMetaField *libBecRuntimePlugin::k_cameraCtrl;
igMetaField *libBecRuntimePlugin::k_point01;
igMetaField *libBecRuntimePlugin::k_bkColor;
igMetaField *libBecRuntimePlugin::k_cpTransform;
igMetaField *libBecRuntimePlugin::k_shadow01;
igMetaField *libBecRuntimePlugin::k_generater;
igMetaField *libBecRuntimePlugin::k_hitLandModel;
igMetaField *libBecRuntimePlugin::k_hitLandDeliv;
igMetaField *libBecRuntimePlugin::k_sound;
igMetaField *libBecRuntimePlugin::k_seCtl;
igMetaField *libBecRuntimePlugin::k_actionStarter;
igMetaField *libBecRuntimePlugin::k_layerCtl;
igMetaField *libBecRuntimePlugin::k_font;
igMetaField *libBecRuntimePlugin::k_switchCtrl;
igMetaField *libBecRuntimePlugin::k_lightCtrl;
igMetaField *libBecRuntimePlugin::k_numberCtrl;
igMetaField *libBecRuntimePlugin::k_staticInfoCtl;
igMetaField *libBecRuntimePlugin::k_movie;
igMetaField *libBecRuntimePlugin::k_dbManager;
igMetaField *libBecRuntimePlugin::k_saveUtil;
igMetaField *libBecRuntimePlugin::k_textureCtrl;
igMetaField *libBecRuntimePlugin::k_system;
igMetaField *libBecRuntimePlugin::k_messenger;
igMetaField *libBecRuntimePlugin::k_fileList;
igMetaField *libBecRuntimePlugin::k_padManager;
igMetaField *libBecRuntimePlugin::k_cri;
igMetaField *libBecRuntimePlugin::k_luaInterface;
igMetaField *libBecRuntimePlugin::k_demoManager;
igMetaField *libBecRuntimePlugin::k_timer;
igMetaField *libBecRuntimePlugin::k_memory;

igMetaObject *libBecRuntimePlugin::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *libBecRuntimePlugin::retrieveVTablePointer()
{
    libBecRuntimePlugin temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void libBecRuntimePlugin::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *libBecRuntimePlugin::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beParticleCtrl2::arkRegister, beLua_EnsureRegistered, Gap::Bec::beMatCtrl::arkRegister, Gap::Bec::beSelectCtrl::arkRegister, beWaterPlain_EnsureRegistered, Gap::Bec::beAction2::arkRegister, Gap::Bec::beMeterCtrl::arkRegister, Gap::Bec::beTargetObj::arkRegister, Gap::Bec::beWeapon::arkRegister, Gap::Bec::beCameraCtrl::arkRegister, Gap::Bec::bePoint01::arkRegister, Gap::Bec::beBkColor::arkRegister, Gap::Bec::beChangePosTransform::arkRegister, Gap::Bec::beShadow01::arkRegister, Gap::Bec::beGenerater::arkRegister, Gap::Bec::beHitLandModel::arkRegister, Gap::Bec::beHitLandDeliv::arkRegister, Gap::Bec::beSound::arkRegister, Gap::Bec::beSeCtl::arkRegister, Gap::Bec::beActionStarter::arkRegister, Gap::Bec::beLayerCtl::arkRegister, Gap::Bec::beFont::arkRegister, Gap::Bec::beSwitchCtrl::arkRegister, Gap::Bec::beLightCtrl::arkRegister, Gap::Bec::beNumberCtrl::arkRegister, Gap::Bec::beStaticInfoCtl::arkRegister, Gap::Bec::beMovie::arkRegister, Gap::Bec::beDBManager::arkRegister, Gap::Bec::beSaveUtil::arkRegister, Gap::Bec::beTextureCtrl::arkRegister, Gap::Bec::beSystem::arkRegister, Gap::Bec::beMessenger::arkRegister, Gap::Bec::beFileListInfoManager::arkRegister, Gap::Bec::bePadManager::arkRegister, Gap::Bec::beCri::arkRegister, Gap::Bec::be::arkRegister, Gap::Bec::beDemoManager::arkRegister, Gap::Bec::beTimer::arkRegister, Gap::Bec::beMemory::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInsightPlugin::arkRegisterInternal,
        Gap::Insight::igInsightPlugin::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "libBecRuntimePlugin",
        sizeof(libBecRuntimePlugin),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void libBecRuntimePlugin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_particleCtrl2", "_luaManager", "_matCtrl", "_selectCtrl", "_waterPlain", "_action2", "_meterCtrl", "_targetObj", "_weapon", "_cameraCtrl", "_point01", "_bkColor", "_cpTransform", "_shadow01", "_generater", "_hitLandModel", "_hitLandDeliv", "_sound", "_seCtl", "_actionStarter", "_layerCtl", "_font", "_switchCtrl", "_lightCtrl", "_numberCtrl", "_staticInfoCtl", "_movie", "_dbManager", "_saveUtil", "_textureCtrl", "_system", "_messenger", "_fileList", "_padManager", "_cri", "_luaInterface", "_demoManager", "_timer", "_memory" };
    static igMetaField **enumStorage[] = { &k_particleCtrl2, &k_luaManager, &k_matCtrl, &k_selectCtrl, &k_waterPlain, &k_action2, &k_meterCtrl, &k_targetObj, &k_weapon, &k_cameraCtrl, &k_point01, &k_bkColor, &k_cpTransform, &k_shadow01, &k_generater, &k_hitLandModel, &k_hitLandDeliv, &k_sound, &k_seCtl, &k_actionStarter, &k_layerCtl, &k_font, &k_switchCtrl, &k_lightCtrl, &k_numberCtrl, &k_staticInfoCtl, &k_movie, &k_dbManager, &k_saveUtil, &k_textureCtrl, &k_system, &k_messenger, &k_fileList, &k_padManager, &k_cri, &k_luaInterface, &k_demoManager, &k_timer, &k_memory };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128, 132, 136, 140, 144, 148, 152, 156, 160 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 39);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beParticleCtrl2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)beLua_GetOrCreateMetaObject();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beMatCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beSelectCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)beWaterPlain_GetOrCreateMetaObject();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Bec::beAction2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Bec::beMeterCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Bec::beTargetObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beWeapon::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Bec::beCameraCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Bec::bePoint01::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Bec::beBkColor::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Bec::beChangePosTransform::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::Bec::beShadow01::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->_metaObject = (int)Gap::Bec::beGenerater::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_metaObject = (int)Gap::Bec::beHitLandModel::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->_metaObject = (int)Gap::Bec::beHitLandDeliv::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)Gap::Bec::beSound::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->_metaObject = (int)Gap::Bec::beSeCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->_metaObject = (int)Gap::Bec::beActionStarter::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->_metaObject = (int)Gap::Bec::beLayerCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->_metaObject = (int)Gap::Bec::beFont::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 22);
        metaField->_metaObject = (int)Gap::Bec::beSwitchCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 23);
        metaField->_metaObject = (int)Gap::Bec::beLightCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 24);
        metaField->_metaObject = (int)Gap::Bec::beNumberCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 25);
        metaField->_metaObject = (int)Gap::Bec::beStaticInfoCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 26);
        metaField->_metaObject = (int)Gap::Bec::beMovie::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 27);
        metaField->_metaObject = (int)Gap::Bec::beDBManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 28);
        metaField->_metaObject = (int)Gap::Bec::beSaveUtil::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 29);
        metaField->_metaObject = (int)Gap::Bec::beTextureCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 30);
        metaField->_metaObject = (int)Gap::Bec::beSystem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 31);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 32);
        metaField->_metaObject = (int)Gap::Bec::beFileListInfoManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 33);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 34);
        metaField->_metaObject = (int)Gap::Bec::beCri::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 35);
        metaField->_metaObject = (int)Gap::Bec::be::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 36);
        metaField->_metaObject = (int)Gap::Bec::beDemoManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 37);
        metaField->_metaObject = (int)Gap::Bec::beTimer::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 38);
        metaField->_metaObject = (int)Gap::Bec::beMemory::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

