namespace Gap {
namespace Attrs {

igMetaObject *igColorMaskAttr::_Meta;
igMetaField *igColorMaskAttr::k_red;
igMetaField *igColorMaskAttr::k_green;
igMetaField *igColorMaskAttr::k_blue;
igMetaField *igColorMaskAttr::k_alpha;
igMetaField *igColorMaskAttr::k_unused;

igColorMaskAttr *igColorMaskAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igColorMaskAttr *)_Meta->createInstance(pool);
}

igMetaObject *igColorMaskAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igColorMaskAttr::retrieveVTablePointer()
{
    igColorMaskAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igColorMaskAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igColorMaskAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igColorMaskAttr",
        sizeof(igColorMaskAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igColorMaskAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_red", "_green", "_blue", "_alpha", "_unused" };
    static igMetaField **enumStorage[] = { &k_red, &k_green, &k_blue, &k_alpha, &k_unused };
    static int offsets[] = { 12, 13, 14, 15, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
