namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlD0::_Meta;
igMetaField *beNDMWStatusCtrlD0::k_isBankFolder;
igMetaField *beNDMWStatusCtrlD0::k_kindList;
igMetaField *beNDMWStatusCtrlD0::k_isAbType;
igMetaField *beNDMWStatusCtrlD0::k_isEquipDisable;
igMetaField *beNDMWStatusCtrlD0::k_isUnknownEnable;
igMetaField *beNDMWStatusCtrlD0::k_isUnknownDisable;
igMetaField *beNDMWStatusCtrlD0::k_isAutoClose;
igMetaField *beNDMWStatusCtrlD0::k_decideList;

beNDMWStatusCtrlD0 *beNDMWStatusCtrlD0::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlD0 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusCtrlD0::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlD0::retrieveVTablePointer()
{
    beNDMWStatusCtrlD0 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusCtrlD0::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusCtrlD0::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, Gap::Core::igBoolList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWListCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWListCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusCtrlD0",
        sizeof(beNDMWStatusCtrlD0),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlD0::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isBankFolder", "_kindList", "_isAbType", "_isEquipDisable", "_isUnknownEnable", "_isUnknownDisable", "_isAutoClose", "_decideList" };
    static igMetaField **enumStorage[] = { &k_isBankFolder, &k_kindList, &k_isAbType, &k_isEquipDisable, &k_isUnknownEnable, &k_isUnknownDisable, &k_isAutoClose, &k_decideList };
    static int offsets[] = { 96, 100, 104, 108, 109, 110, 111, 112 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Core::igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

