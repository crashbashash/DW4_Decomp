namespace Gap {
namespace Attrs {

igMetaObject *igPolygonModeAttr::_Meta;
igMetaField *igPolygonModeAttr::k_mode;

igMetaObject *igPolygonModeAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPolygonModeAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPolygonModeAttr::retrieveVTablePointer()
{
    igPolygonModeAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPolygonModeAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPolygonModeAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igPolygonModeAttr",
        sizeof(igPolygonModeAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPolygonModeAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_mode" };
    static igMetaField **enumStorage[] = { &k_mode };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_RENDER_MODE_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
