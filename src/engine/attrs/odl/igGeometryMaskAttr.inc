namespace Gap {
namespace Attrs {

igMetaObject *igGeometryMaskAttr::_Meta;
igMetaField *igGeometryMaskAttr::k_mask;

igGeometryMaskAttr *igGeometryMaskAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGeometryMaskAttr *)_Meta->createInstance(pool);
}

igMetaObject *igGeometryMaskAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometryMaskAttr::retrieveVTablePointer()
{
    igGeometryMaskAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGeometryMaskAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometryMaskAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igGeometryMaskAttr",
        sizeof(igGeometryMaskAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igGeometryMaskAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_mask" };
    static igMetaField **enumStorage[] = { &k_mask };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
