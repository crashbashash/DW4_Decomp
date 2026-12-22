namespace Gap {
namespace Gui {

igMetaObject *igBitmapFont::_Meta;
igMetaField *igBitmapFont::k_charMetricsList;
igMetaField *igBitmapFont::k_textureBind;

igMetaObject *igBitmapFont::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBitmapFont::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBitmapFont::retrieveVTablePointer()
{
    igBitmapFont temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBitmapFont::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBitmapFont::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCharMetricsList::arkRegister, igTextureBindAttr::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igFont::arkRegisterInternal,
        igFont::getClassMeta,
        getClassMetaSafe,
        "igBitmapFont",
        sizeof(igBitmapFont),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBitmapFont::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_charMetricsList", "_textureBind" };
    static igMetaField **enumStorage[] = { &k_charMetricsList, &k_textureBind };
    static int offsets[] = { 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igCharMetricsList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
