namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlSkill::_Meta;
igMetaField *beNDMWStatusCtrlSkill::k_skillMenu;
igMetaField *beNDMWStatusCtrlSkill::k_shinkaCtrl;
igMetaField *beNDMWStatusCtrlSkill::k_skillList;

beNDMWStatusCtrlSkill *beNDMWStatusCtrlSkill::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlSkill *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusCtrlSkill::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlSkill::retrieveVTablePointer()
{
    beNDMWStatusCtrlSkill temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusCtrlSkill::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusCtrlSkill::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWShinkaCtrl::arkRegister, Gap::Core::igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWListCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWListCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusCtrlSkill",
        sizeof(beNDMWStatusCtrlSkill),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlSkill::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_skillMenu", "_shinkaCtrl", "_skillList" };
    static igMetaField **enumStorage[] = { &k_skillMenu, &k_shinkaCtrl, &k_skillList };
    static int offsets[] = { 96, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beNDMWShinkaCtrl::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

