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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPEBaseInfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlPEBaseInfoWork::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, Gap::Core::igBoolList::arkRegister, Gap::Bec::beMessenger::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlInfoWork::arkRegisterInternal,
        Gap::Bec::beModelCtrlInfoWork::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlPEBaseInfoWork",
        sizeof(beNDMWMdlPEBaseInfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMdlPEBaseInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isPlayer", "_dispRamNoList", "_dispPosNoList", "_timerList", "_isFirstList", "_poisonDamage", "_poisonEndurance", "_downDataList", "_upDataList", "_messenger" };
    static igMetaField **enumStorage[] = { &k_isPlayer, &k_dispRamNoList, &k_dispPosNoList, &k_timerList, &k_isFirstList, &k_poisonDamage, &k_poisonEndurance, &k_downDataList, &k_upDataList, &k_messenger };
    static int offsets[] = { 236, 240, 244, 248, 252, 256, 260, 264, 268, 272 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Core::igBoolList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

