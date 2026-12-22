namespace Gap {
namespace Gui {

igMetaObject *igTextElement::_Meta;
igMetaField *igTextElement::k_font;
igMetaField *igTextElement::k_geometryAttr;
igMetaField *igTextElement::k_text;

igMetaObject *igTextElement::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextElement::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextElement::retrieveVTablePointer()
{
    igTextElement temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextElement::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextElement::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFont::arkRegister, igGeometryAttr::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGeometryElement::arkRegisterInternal,
        igGeometryElement::getClassMeta,
        getClassMetaSafe,
        "igTextElement",
        sizeof(igTextElement),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTextElement::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_font", "_geometryAttr", "_text" };
    static igMetaField **enumStorage[] = { &k_font, &k_geometryAttr, &k_text };
    static int offsets[] = { 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFont::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGeometryAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault("");
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
