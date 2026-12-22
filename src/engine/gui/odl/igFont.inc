namespace Gap {
namespace Gui {

igMetaObject *igFont::_Meta;
igMetaField *igFont::k_height;
igMetaField *igFont::k_baseLine;
igMetaField *igFont::k_attrList;
igMetaField *igFont::k_vertexFlags;

igMetaObject *igFont::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFont::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igFont::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFont::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igFont",
        sizeof(igFont),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFont::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_height", "_baseLine", "_attrList", "_vertexFlags" };
    static igMetaField **enumStorage[] = { &k_height, &k_baseLine, &k_attrList, &k_vertexFlags };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
