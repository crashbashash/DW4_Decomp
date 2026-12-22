namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadCtrl2CommonIntf::_Meta;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_name;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_messenger;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_system;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_inforam;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_insight;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_slotSaveData;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_gameUseData;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_flagWork;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_nextStat;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_intfStat;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_mcUtilCtrl;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_kindHard;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_difficultMode;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_isTitle;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_utilUsePlNo;

beNDMWLoadCtrl2CommonIntf *beNDMWLoadCtrl2CommonIntf::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadCtrl2CommonIntf *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadCtrl2CommonIntf::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadCtrl2CommonIntf::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadCtrl2CommonIntf::retrieveVTablePointer()
{
    beNDMWLoadCtrl2CommonIntf temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWLoadCtrl2CommonIntf::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadCtrl2CommonIntf::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessenger::arkRegister, Gap::Bec::beSystem::arkRegister, Gap::Bec::beBaseInfoRam::arkRegister, Gap::Insight::igInsightCore::arkRegister, Gap::Bec::beNDMWLoadSlotPlayerList::arkRegister, Gap::Bec::beNDMWDegiDataList::arkRegister, Gap::Bec::beNDMWLoadSavePlWorkList::arkRegister, Gap::Bec::beNDMWMcUtilCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadCtrl2CommonIntf",
        sizeof(beNDMWLoadCtrl2CommonIntf),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadCtrl2CommonIntf::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_system", "_inforam", "_insight", "_slotSaveData", "_gameUseData", "_flagWork", "_nextStat", "_intfStat", "_mcUtilCtrl", "_kindHard", "_difficultMode", "_isTitle", "_utilUsePlNo" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_system, &k_inforam, &k_insight, &k_slotSaveData, &k_gameUseData, &k_flagWork, &k_nextStat, &k_intfStat, &k_mcUtilCtrl, &k_kindHard, &k_difficultMode, &k_isTitle, &k_utilUsePlNo };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 14);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("COMMONINTF");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beBaseInfoRam::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Insight::igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadSlotPlayerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Bec::beNDMWDegiDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadSavePlWorkList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMcUtilCtrl::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

