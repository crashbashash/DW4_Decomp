namespace Gap {
namespace Sg {

igProbe *igProbe::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igProbe *)_Meta->createInstance(pool);
}

igMetaObject *igProbe::_Meta;
igMetaField *igProbe::k_volume;
igMetaField *igProbe::k_rays;
igMetaField *igProbe::k_intersectFaceType;

igMetaObject *igProbe::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igProbe::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igProbe::retrieveVTablePointer()
{
    igProbe temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igProbe::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igProbe::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVolume::arkRegister, igRayList::arkRegister, igIntList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igProbe",
        sizeof(igProbe),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igProbe::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_volume", "_rays", "_intersectFaceType" };
    static igMetaField **enumStorage[] = { &k_volume, &k_rays, &k_intersectFaceType };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVolume::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igRayList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
