namespace Gap {
namespace Attrs {

igMetaObject *igDepthStateAttr::_Meta;
igMetaField *igDepthStateAttr::k_enabled;

igDepthStateAttr *igDepthStateAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDepthStateAttr *)_Meta->createInstance(pool);
}

igMetaObject *igDepthStateAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDepthStateAttr::retrieveVTablePointer()
{
    igDepthStateAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDepthStateAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDepthStateAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igDepthStateAttr",
        sizeof(igDepthStateAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDepthStateAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_enabled" };
    static igMetaField **enumStorage[] = { &k_enabled };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
