namespace Gap {
namespace Gui {

igMetaObject *igGeometryElement::_Meta;
igMetaField *igGeometryElement::k_geometry;
igMetaField *igGeometryElement::k_defaultSize;
igMetaField *igGeometryElement::k_color;
igMetaField *igGeometryElement::k_sharableAttrs;

igMetaObject *igGeometryElement::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGeometryElement::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igGeometryElement::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometryElement::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometry::arkRegister, igAttrList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igGeometryElement",
        sizeof(igGeometryElement),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGeometryElement::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_geometry", "_defaultSize", "_color", "_sharableAttrs" };
    static igMetaField **enumStorage[] = { &k_geometry, &k_defaultSize, &k_color, &k_sharableAttrs };
    static int offsets[] = { 8, 12, 24, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGeometry::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
