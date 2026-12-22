namespace Gap {
namespace Bec {

igMetaObject *libNdmwRuntimePlugin::_Meta;
igMetaField *libNdmwRuntimePlugin::k_afsSetup;
igMetaField *libNdmwRuntimePlugin::k_stageCtl;
igMetaField *libNdmwRuntimePlugin::k_panelWaza;
igMetaField *libNdmwRuntimePlugin::k_logo;
igMetaField *libNdmwRuntimePlugin::k_title2;
igMetaField *libNdmwRuntimePlugin::k_loadCtrl2;
igMetaField *libNdmwRuntimePlugin::k_loadIntf2;
igMetaField *libNdmwRuntimePlugin::k_saveCtrl;
igMetaField *libNdmwRuntimePlugin::k_saveIntf;
igMetaField *libNdmwRuntimePlugin::k_gameRam;
igMetaField *libNdmwRuntimePlugin::k_status;
igMetaField *libNdmwRuntimePlugin::k_mdlPlayer;
igMetaField *libNdmwRuntimePlugin::k_mdlPlayer2;
igMetaField *libNdmwRuntimePlugin::k_mdlPBullet;
igMetaField *libNdmwRuntimePlugin::k_mdlEnemy;
igMetaField *libNdmwRuntimePlugin::k_mdlEBullet;
igMetaField *libNdmwRuntimePlugin::k_mdlObject;
igMetaField *libNdmwRuntimePlugin::k_mdlItem;
igMetaField *libNdmwRuntimePlugin::k_mdlEffect;
igMetaField *libNdmwRuntimePlugin::k_mdlMapBase;
igMetaField *libNdmwRuntimePlugin::k_mdlMapCursor;

igMetaObject *libNdmwRuntimePlugin::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *libNdmwRuntimePlugin::retrieveVTablePointer()
{
    libNdmwRuntimePlugin temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void libNdmwRuntimePlugin::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *libNdmwRuntimePlugin::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWAfsSetup::arkRegister, beNDMWStageCtl::arkRegister, beNDMWPanelWaza::arkRegister, beNDMWLogo::arkRegister, beNDMWTitle2::arkRegister, beNDMWLoadCtrl2::arkRegister, beNDMWLoadIntf2::arkRegister, beNDMWSaveCtrl::arkRegister, beNDMWSaveIntf::arkRegister, beNDMWGameRam::arkRegister, beNDMWStatus::arkRegister, beNDMWMdlPlayer::arkRegister, beNDMWMdlPlayer2::arkRegister, beNDMWMdlPBullet::arkRegister, beNDMWMdlEnemy::arkRegister, beNDMWMdlEBullet::arkRegister, beNDMWMdlObject::arkRegister, beNDMWMdlItem::arkRegister, beNDMWMdlEffect::arkRegister, beNDMWMdlMapBase::arkRegister, beNDMWMdlMapCursor::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInsightPlugin::arkRegisterInternal,
        igInsightPlugin::getClassMeta,
        getClassMetaSafe,
        "libNdmwRuntimePlugin",
        sizeof(libNdmwRuntimePlugin),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void libNdmwRuntimePlugin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_afsSetup", "_stageCtl", "_panelWaza", "_logo", "_title2", "_loadCtrl2", "_loadIntf2", "_saveCtrl", "_saveIntf", "_gameRam", "_status", "_mdlPlayer", "_mdlPlayer2", "_mdlPBullet", "_mdlEnemy", "_mdlEBullet", "_mdlObject", "_mdlItem", "_mdlEffect", "_mdlMapBase", "_mdlMapCursor" };
    static igMetaField **enumStorage[] = { &k_afsSetup, &k_stageCtl, &k_panelWaza, &k_logo, &k_title2, &k_loadCtrl2, &k_loadIntf2, &k_saveCtrl, &k_saveIntf, &k_gameRam, &k_status, &k_mdlPlayer, &k_mdlPlayer2, &k_mdlPBullet, &k_mdlEnemy, &k_mdlEBullet, &k_mdlObject, &k_mdlItem, &k_mdlEffect, &k_mdlMapBase, &k_mdlMapCursor };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 21);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWAfsSetup::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWStageCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWPanelWaza::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beNDMWLogo::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNDMWTitle2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beNDMWLoadCtrl2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beNDMWLoadIntf2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = beNDMWSaveCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beNDMWSaveIntf::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beNDMWGameRam::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = beNDMWStatus::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beNDMWMdlPlayer::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = beNDMWMdlPlayer2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = beNDMWMdlPBullet::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = beNDMWMdlEnemy::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = beNDMWMdlEBullet::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = beNDMWMdlObject::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = beNDMWMdlItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = beNDMWMdlEffect::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = beNDMWMdlMapBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = beNDMWMdlMapCursor::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

