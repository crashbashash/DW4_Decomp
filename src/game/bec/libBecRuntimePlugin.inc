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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void libBecRuntimePlugin::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *libBecRuntimePlugin::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beParticleCtrl2::arkRegister, beLua::arkRegister, beMatCtrl::arkRegister, beSelectCtrl::arkRegister, beWaterPlain::arkRegister, beAction2::arkRegister, beMeterCtrl::arkRegister, beTargetObj::arkRegister, beWeapon::arkRegister, beCameraCtrl::arkRegister, bePoint01::arkRegister, beBkColor::arkRegister, beChangePosTransform::arkRegister, beShadow01::arkRegister, beGenerater::arkRegister, beHitLandModel::arkRegister, beHitLandDeliv::arkRegister, beSound::arkRegister, beSeCtl::arkRegister, beActionStarter::arkRegister, beLayerCtl::arkRegister, beFont::arkRegister, beSwitchCtrl::arkRegister, beLightCtrl::arkRegister, beNumberCtrl::arkRegister, beStaticInfoCtl::arkRegister, beMovie::arkRegister, beDBManager::arkRegister, beSaveUtil::arkRegister, beTextureCtrl::arkRegister, beSystem::arkRegister, beMessenger::arkRegister, beFileListInfoManager::arkRegister, bePadManager::arkRegister, beCri::arkRegister, be::arkRegister, beDemoManager::arkRegister, beTimer::arkRegister, beMemory::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInsightPlugin::arkRegisterInternal,
        igInsightPlugin::getClassMeta,
        getClassMetaSafe,
        "libBecRuntimePlugin",
        sizeof(libBecRuntimePlugin),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void libBecRuntimePlugin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_particleCtrl2", "_luaManager", "_matCtrl", "_selectCtrl", "_waterPlain", "_action2", "_meterCtrl", "_targetObj", "_weapon", "_cameraCtrl", "_point01", "_bkColor", "_cpTransform", "_shadow01", "_generater", "_hitLandModel", "_hitLandDeliv", "_sound", "_seCtl", "_actionStarter", "_layerCtl", "_font", "_switchCtrl", "_lightCtrl", "_numberCtrl", "_staticInfoCtl", "_movie", "_dbManager", "_saveUtil", "_textureCtrl", "_system", "_messenger", "_fileList", "_padManager", "_cri", "_luaInterface", "_demoManager", "_timer", "_memory" };
    static igMetaField **enumStorage[] = { &k_particleCtrl2, &k_luaManager, &k_matCtrl, &k_selectCtrl, &k_waterPlain, &k_action2, &k_meterCtrl, &k_targetObj, &k_weapon, &k_cameraCtrl, &k_point01, &k_bkColor, &k_cpTransform, &k_shadow01, &k_generater, &k_hitLandModel, &k_hitLandDeliv, &k_sound, &k_seCtl, &k_actionStarter, &k_layerCtl, &k_font, &k_switchCtrl, &k_lightCtrl, &k_numberCtrl, &k_staticInfoCtl, &k_movie, &k_dbManager, &k_saveUtil, &k_textureCtrl, &k_system, &k_messenger, &k_fileList, &k_padManager, &k_cri, &k_luaInterface, &k_demoManager, &k_timer, &k_memory };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128, 132, 136, 140, 144, 148, 152, 156, 160 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 39);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beParticleCtrl2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beLua::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beMatCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beSelectCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beWaterPlain::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beAction2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beMeterCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = beTargetObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beWeapon::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beCameraCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = bePoint01::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beBkColor::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = beChangePosTransform::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = beShadow01::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = beGenerater::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = beHitLandModel::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = beHitLandDeliv::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = beSound::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = beSeCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = beActionStarter::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = beLayerCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_metaObject = beFont::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->_metaObject = beSwitchCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_metaObject = beLightCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->_metaObject = beNumberCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_metaObject = beStaticInfoCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = beMovie::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_metaObject = beDBManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 28);
        metaField->_metaObject = beSaveUtil::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 29);
        metaField->_metaObject = beTextureCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 30);
        metaField->_metaObject = beSystem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 31);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 32);
        metaField->_metaObject = beFileListInfoManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 33);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 34);
        metaField->_metaObject = beCri::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 35);
        metaField->_metaObject = be::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 36);
        metaField->_metaObject = beDemoManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 37);
        metaField->_metaObject = beTimer::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 38);
        metaField->_metaObject = beMemory::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

