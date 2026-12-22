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

beNDMWPanelWazaInfoWork *beNDMWPanelWazaInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWPanelWazaInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWPanelWazaInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWPanelWazaInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWPanelWazaInfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWPanelObjectWaza::arkRegister, beNDMWPanelObjectItem::arkRegister, beNDMWPanelObjectStat::arkRegister, beNDMWMdlPlayerInfoWork::arkRegister, igStringRefList::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWPanelWazaInfoWork",
        sizeof(beNDMWPanelWazaInfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWPanelWazaInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_page", "_isWindowGenerate", "_isCursorGenerate", "_panelWaza", "_panelItem", "_panelStat", "_retIsFire", "_retWazaLabel", "_playerWork", "_textSetList", "_textColorList" };
    static igMetaField **enumStorage[] = { &k_page, &k_isWindowGenerate, &k_isCursorGenerate, &k_panelWaza, &k_panelItem, &k_panelStat, &k_retIsFire, &k_retWazaLabel, &k_playerWork, &k_textSetList, &k_textColorList };
    static int offsets[] = { 8, 12, 13, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beNDMWPanelObjectWaza::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNDMWPanelObjectItem::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beNDMWPanelObjectStat::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beNDMWMdlPlayerInfoWork::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

