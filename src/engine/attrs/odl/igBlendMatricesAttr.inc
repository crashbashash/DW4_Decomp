namespace Gap {
namespace Attrs {

igMetaObject *igBlendMatricesAttr::_Meta;
igMetaField *igBlendMatricesAttr::k_matrixCache;
igMetaField *igBlendMatricesAttr::k_currentMatrixCount;
igMetaField *igBlendMatricesAttr::k_matrixCacheCapacity;

igBlendMatricesAttr *igBlendMatricesAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBlendMatricesAttr *)_Meta->createInstance(pool);
}

igMetaObject *igBlendMatricesAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendMatricesAttr::retrieveVTablePointer()
{
    igBlendMatricesAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBlendMatricesAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendMatricesAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igBlendMatricesAttr",
        sizeof(igBlendMatricesAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBlendMatricesAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_matrixCache", "_currentMatrixCount", "_matrixCacheCapacity" };
    static igMetaField **enumStorage[] = { &k_matrixCache, &k_currentMatrixCount, &k_matrixCacheCapacity };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
