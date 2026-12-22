namespace Gap {
namespace Sg {

igRenderPackage *igRenderPackage::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRenderPackage *)_Meta->createInstance(pool);
}

igMetaObject *igRenderPackage::_Meta;
igMetaField *igRenderPackage::k_stateAttrs;
igMetaField *igRenderPackage::k_cachedStateAttrs;
igMetaField *igRenderPackage::k_geomAttrs;
igMetaField *igRenderPackage::k_sortingCache;
igMetaField *igRenderPackage::k_distance;
igMetaField *igRenderPackage::k_theMass;

igMetaObject *igRenderPackage::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRenderPackage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRenderPackage::retrieveVTablePointer()
{
    igRenderPackage temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRenderPackage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRenderPackage::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNonRefCountedAttrList::arkRegister, igRenderPackageList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRenderPackage",
        sizeof(igRenderPackage),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRenderPackage::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_stateAttrs", "_cachedStateAttrs", "_geomAttrs", "_sortingCache", "_distance", "_theMass" };
    static igMetaField **enumStorage[] = { &k_stateAttrs, &k_cachedStateAttrs, &k_geomAttrs, &k_sortingCache, &k_distance, &k_theMass };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igRenderPackageList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
