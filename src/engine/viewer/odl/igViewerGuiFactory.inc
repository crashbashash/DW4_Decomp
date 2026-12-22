namespace Gap {
namespace Viewer {

igMetaObject *igViewerGuiFactory::_Meta;
igMetaField *igViewerGuiFactory::k_menuBackColor;
igMetaField *igViewerGuiFactory::k_menuItemForeColor;
igMetaField *igViewerGuiFactory::k_menuMarkColor;
igMetaField *igViewerGuiFactory::k_iconBackColor;
igMetaField *igViewerGuiFactory::k_bigIconColor;
igMetaField *igViewerGuiFactory::k_bigIconHighlightColor;
igMetaField *igViewerGuiFactory::k_smallIconOnOffColor;
igMetaField *igViewerGuiFactory::k_font;

igMetaObject *igViewerGuiFactory::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewerGuiFactory::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerGuiFactory::retrieveVTablePointer()
{
    igViewerGuiFactory temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerGuiFactory::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerGuiFactory::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBasicColorChanger::arkRegister, igOnOffColorChanger::arkRegister, igBitmapFont::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igViewerGuiFactory",
        sizeof(igViewerGuiFactory),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerGuiFactory::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_menuBackColor", "_menuItemForeColor", "_menuMarkColor", "_iconBackColor", "_bigIconColor", "_bigIconHighlightColor", "_smallIconOnOffColor", "_font" };
    static igMetaField **enumStorage[] = { &k_menuBackColor, &k_menuItemForeColor, &k_menuMarkColor, &k_iconBackColor, &k_bigIconColor, &k_bigIconHighlightColor, &k_smallIconOnOffColor, &k_font };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igBasicColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igBasicColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igOnOffColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igBasicColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igOnOffColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igOnOffColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igOnOffColorChanger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igBitmapFont::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

