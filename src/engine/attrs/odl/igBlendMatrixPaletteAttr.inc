namespace Gap {
namespace Attrs {

igMetaObject *igBlendMatrixPaletteAttr::_Meta;
igMetaField *igBlendMatrixPaletteAttr::k_matrixCache;
igMetaField *igBlendMatrixPaletteAttr::k_matrixIndices;
igMetaField *igBlendMatrixPaletteAttr::k_currentMatrixCount;
igMetaField *igBlendMatrixPaletteAttr::k_capacity;

igBlendMatrixPaletteAttr *igBlendMatrixPaletteAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBlendMatrixPaletteAttr *)_Meta->createInstance(pool);
}

igMetaObject *igBlendMatrixPaletteAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBlendMatrixPaletteAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendMatrixPaletteAttr::retrieveVTablePointer()
{
    igBlendMatrixPaletteAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBlendMatrixPaletteAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendMatrixPaletteAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igBlendMatrixPaletteAttr",
        sizeof(igBlendMatrixPaletteAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBlendMatrixPaletteAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_matrixCache", "_matrixIndices", "_currentMatrixCount", "_capacity" };
    static igMetaField **enumStorage[] = { &k_matrixCache, &k_matrixIndices, &k_currentMatrixCount, &k_capacity };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igUnsignedIntMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
