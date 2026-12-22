namespace Gap {
namespace Gui {

igMetaObject *igMouseCursor::_Meta;
igMetaField *igMouseCursor::k_geometryElement;
igMetaField *igMouseCursor::k_offset;

igMetaObject *igMouseCursor::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMouseCursor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMouseCursor::retrieveVTablePointer()
{
    igMouseCursor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMouseCursor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMouseCursor::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometryElement::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMouseCursor",
        sizeof(igMouseCursor),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMouseCursor::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool };
    static const char *names[] = { "_geometryElement", "_offset" };
    static igMetaField **enumStorage[] = { &k_geometryElement, &k_offset };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGeometryElement::getClassTypeLazy();
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
