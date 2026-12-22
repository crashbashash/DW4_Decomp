namespace Gap {
namespace Viewer {

igMetaObject *igStatisticsItem::_Meta;
igMetaField *igStatisticsItem::k_value;
igMetaField *igStatisticsItem::k_maximumValue;
igMetaField *igStatisticsItem::k_useMultiplier;
igMetaField *igStatisticsItem::k_text;
igMetaField *igStatisticsItem::k_numberFormat;
igMetaField *igStatisticsItem::k_visible;
igMetaField *igStatisticsItem::k_displayComponent;
igMetaField *igStatisticsItem::k_aspect;
igMetaField *igStatisticsItem::k_textElement;
igMetaField *igStatisticsItem::k_manager;
igMetaField *igStatisticsItem::k_statId;
igMetaField *igStatisticsItem::k_otherId;

igMetaObject *igStatisticsItem::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStatisticsItem::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStatisticsItem::retrieveVTablePointer()
{
    igStatisticsItem temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStatisticsItem::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStatisticsItem::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponent::arkRegister, igDefaultAspect::arkRegister, igTextElement::arkRegister, igViewerStatisticsManager::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igStatisticsItem",
        sizeof(igStatisticsItem),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igStatisticsItem::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_value", "_maximumValue", "_useMultiplier", "_text", "_numberFormat", "_visible", "_displayComponent", "_aspect", "_textElement", "_manager", "_statId", "_otherId" };
    static igMetaField **enumStorage[] = { &k_value, &k_maximumValue, &k_useMultiplier, &k_text, &k_numberFormat, &k_visible, &k_displayComponent, &k_aspect, &k_textElement, &k_manager, &k_statId, &k_otherId };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igDefaultAspect::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igTextElement::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igViewerStatisticsManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(-1);
        metaField->_getMetaEnumFunction = IG_GFX_STATISTIC_GetMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

