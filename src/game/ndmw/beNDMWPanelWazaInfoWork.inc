namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelWazaInfoWork::_Meta;
igMetaField *beNDMWPanelWazaInfoWork::k_page;
igMetaField *beNDMWPanelWazaInfoWork::k_isWindowGenerate;
igMetaField *beNDMWPanelWazaInfoWork::k_isCursorGenerate;
igMetaField *beNDMWPanelWazaInfoWork::k_panelWaza;
igMetaField *beNDMWPanelWazaInfoWork::k_panelItem;
igMetaField *beNDMWPanelWazaInfoWork::k_panelStat;
igMetaField *beNDMWPanelWazaInfoWork::k_retIsFire;
igMetaField *beNDMWPanelWazaInfoWork::k_retWazaLabel;
igMetaField *beNDMWPanelWazaInfoWork::k_playerWork;
igMetaField *beNDMWPanelWazaInfoWork::k_textSetList;
igMetaField *beNDMWPanelWazaInfoWork::k_textColorList;

beNDMWPanelWazaInfoWork *beNDMWPanelWazaInfoWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWPanelWazaInfoWork *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWPanelWazaInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWPanelWazaInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWPanelWazaInfoWork::retrieveVTablePointer()
{
    beNDMWPanelWazaInfoWork temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWPanelWazaInfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWPanelWazaInfoWork::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { beNDMWPanelObjectWaza_EnsureRegistered, beNDMWPanelObjectItem_EnsureRegistered, beNDMWPanelObjectStat_EnsureRegistered, Gap::Bec::beNDMWMdlPlayerInfoWork::arkRegister, Gap::Core::igStringRefList::arkRegister, Gap::Core::igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWPanelWazaInfoWork",
        sizeof(beNDMWPanelWazaInfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWPanelWazaInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_page", "_isWindowGenerate", "_isCursorGenerate", "_panelWaza", "_panelItem", "_panelStat", "_retIsFire", "_retWazaLabel", "_playerWork", "_textSetList", "_textColorList" };
    static igMetaField **enumStorage[] = { &k_page, &k_isWindowGenerate, &k_isCursorGenerate, &k_panelWaza, &k_panelItem, &k_panelStat, &k_retIsFire, &k_retWazaLabel, &k_playerWork, &k_textSetList, &k_textColorList };
    static int offsets[] = { 8, 12, 13, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 11);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)beNDMWPanelObjectWaza_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)beNDMWPanelObjectItem_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)beNDMWPanelObjectStat_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMdlPlayerInfoWork::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Core::igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

