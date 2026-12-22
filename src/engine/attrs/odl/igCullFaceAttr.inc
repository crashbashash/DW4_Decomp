namespace Gap {
namespace Attrs {

igMetaObject *igCullFaceAttr::_Meta;
igMetaField *igCullFaceAttr::k_enabled;
igMetaField *igCullFaceAttr::k_mode;

igCullFaceAttr *igCullFaceAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCullFaceAttr *)_Meta->createInstance(pool);
}

igMetaObject *igCullFaceAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCullFaceAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCullFaceAttr::retrieveVTablePointer()
{
    igCullFaceAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCullFaceAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCullFaceAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igCullFaceAttr",
        sizeof(igCullFaceAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCullFaceAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_enabled", "_mode" };
    static igMetaField **enumStorage[] = { &k_enabled, &k_mode };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_CULL_FACE_MODE_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
