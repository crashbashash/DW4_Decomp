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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void libNdmwRuntimePlugin::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *libNdmwRuntimePlugin::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWAfsSetup::arkRegister, Gap::Bec::beNDMWStageCtl::arkRegister, Gap::Bec::beNDMWPanelWaza::arkRegister, Gap::Bec::beNDMWLogo::arkRegister, Gap::Bec::beNDMWTitle2::arkRegister, Gap::Bec::beNDMWLoadCtrl2::arkRegister, Gap::Bec::beNDMWLoadIntf2::arkRegister, Gap::Bec::beNDMWSaveCtrl::arkRegister, Gap::Bec::beNDMWSaveIntf::arkRegister, beNDMWGameRam_EnsureRegistered, Gap::Bec::beNDMWStatus::arkRegister, Gap::Bec::beNDMWMdlPlayer::arkRegister, Gap::Bec::beNDMWMdlPlayer2::arkRegister, Gap::Bec::beNDMWMdlPBullet::arkRegister, Gap::Bec::beNDMWMdlEnemy::arkRegister, Gap::Bec::beNDMWMdlEBullet::arkRegister, Gap::Bec::beNDMWMdlObject::arkRegister, Gap::Bec::beNDMWMdlItem::arkRegister, Gap::Bec::beNDMWMdlEffect::arkRegister, Gap::Bec::beNDMWMdlMapBase::arkRegister, Gap::Bec::beNDMWMdlMapCursor::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInsightPlugin::arkRegisterInternal,
        Gap::Insight::igInsightPlugin::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "libNdmwRuntimePlugin",
        sizeof(libNdmwRuntimePlugin),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void libNdmwRuntimePlugin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_afsSetup", "_stageCtl", "_panelWaza", "_logo", "_title2", "_loadCtrl2", "_loadIntf2", "_saveCtrl", "_saveIntf", "_gameRam", "_status", "_mdlPlayer", "_mdlPlayer2", "_mdlPBullet", "_mdlEnemy", "_mdlEBullet", "_mdlObject", "_mdlItem", "_mdlEffect", "_mdlMapBase", "_mdlMapCursor" };
    static igMetaField **enumStorage[] = { &k_afsSetup, &k_stageCtl, &k_panelWaza, &k_logo, &k_title2, &k_loadCtrl2, &k_loadIntf2, &k_saveCtrl, &k_saveIntf, &k_gameRam, &k_status, &k_mdlPlayer, &k_mdlPlayer2, &k_mdlPBullet, &k_mdlEnemy, &k_mdlEBullet, &k_mdlObject, &k_mdlItem, &k_mdlEffect, &k_mdlMapBase, &k_mdlMapCursor };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 21);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beNDMWAfsSetup::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beNDMWStageCtl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beNDMWPanelWaza::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLogo::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beNDMWTitle2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadCtrl2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Bec::beNDMWSaveCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beNDMWSaveIntf::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)beNDMWGameRam_GetOrCreateMetaObject();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Bec::beNDMWStatus::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlPlayer::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlPlayer2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlPBullet::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlEnemy::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlEBullet::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlObject::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlEffect::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlMapBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlMapCursor::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

