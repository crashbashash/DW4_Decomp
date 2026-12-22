namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPEBaseInfoWork::_Meta;
igMetaField *beNDMWMdlPEBaseInfoWork::k_isPlayer;
igMetaField *beNDMWMdlPEBaseInfoWork::k_dispRamNoList;
igMetaField *beNDMWMdlPEBaseInfoWork::k_dispPosNoList;
igMetaField *beNDMWMdlPEBaseInfoWork::k_timerList;
igMetaField *beNDMWMdlPEBaseInfoWork::k_isFirstList;
igMetaField *beNDMWMdlPEBaseInfoWork::k_poisonDamage;
igMetaField *beNDMWMdlPEBaseInfoWork::k_poisonEndurance;
igMetaField *beNDMWMdlPEBaseInfoWork::k_downDataList;
igMetaField *beNDMWMdlPEBaseInfoWork::k_upDataList;
igMetaField *beNDMWMdlPEBaseInfoWork::k_messenger;

igMetaObject *beNDMWMdlPEBaseInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPEBaseInfoWork::retrieveVTablePointer()
{
    beNDMWMdlPEBaseInfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPEBaseInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlPEBaseInfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, igBoolList::arkRegister, beMessenger::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlInfoWork::arkRegisterInternal,
        beModelCtrlInfoWork::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlPEBaseInfoWork",
        sizeof(beNDMWMdlPEBaseInfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMdlPEBaseInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isPlayer", "_dispRamNoList", "_dispPosNoList", "_timerList", "_isFirstList", "_poisonDamage", "_poisonEndurance", "_downDataList", "_upDataList", "_messenger" };
    static igMetaField **enumStorage[] = { &k_isPlayer, &k_dispRamNoList, &k_dispPosNoList, &k_timerList, &k_isFirstList, &k_poisonDamage, &k_poisonEndurance, &k_downDataList, &k_upDataList, &k_messenger };
    static int offsets[] = { 236, 240, 244, 248, 252, 256, 260, 264, 268, 272 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

