namespace Gap {
namespace Viewer {

igMetaObject *igViewerStatisticsManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerStatisticsManager::retrieveVTablePointer()
{
    igViewerStatisticsManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerStatisticsManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerStatisticsManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStatisticsItemList::arkRegister, igVisualContext::arkRegister, igViewerGuiFactory::arkRegister, igBoxComponent::arkRegister, igStringObj::arkRegister, igMetaObjectList::arkRegister, igMetaFieldList::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igViewerStatisticsManager",
        sizeof(igViewerStatisticsManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerStatisticsManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_items", "_visualContext", "_guiFactory", "_menu", "_boxComponent", "_string", "_recordStatisticMaximum", "_attrMetaObjects", "_extraSgStatistics", "_attrCount", "_displayListAttrCount", "_textureAttrCount", "_geometryAttrCount", "_geometrySetAttrCount", "_mvmAttrCount" };
    static igMetaField **enumStorage[] = { &k_items, &k_visualContext, &k_guiFactory, &k_menu, &k_boxComponent, &k_string, &k_recordStatisticMaximum, &k_attrMetaObjects, &k_extraSgStatistics, &k_attrCount, &k_displayListAttrCount, &k_textureAttrCount, &k_geometryAttrCount, &k_geometrySetAttrCount, &k_mvmAttrCount };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 15);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igStatisticsItemList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igViewerGuiFactory::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igMetaFieldList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

