namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelObjectWaza::_Meta;
igMetaField *beNDMWPanelObjectWaza::k_page;
igMetaField *beNDMWPanelObjectWaza::k_listFolder;
igMetaField *beNDMWPanelObjectWaza::k_listColor;

igMetaObject *beNDMWPanelObjectWaza::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWPanelObjectWaza::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWPanelObjectWaza::retrieveVTablePointer()
{
    beNDMWPanelObjectWaza temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWPanelObjectWaza::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWPanelObjectWaza::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObjectList::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWPanelObject::arkRegisterInternal,
        beNDMWPanelObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWPanelObjectWaza",
        sizeof(beNDMWPanelObjectWaza),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWPanelObjectWaza::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_listFolder", "_listColor" };
    static igMetaField **enumStorage[] = { &k_listFolder, &k_listColor };
    static int offsets[] = { 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_page");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(0);
        metaField->_externalEnumStorage = &k_page;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

