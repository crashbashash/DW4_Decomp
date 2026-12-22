namespace Gap {
namespace Sg {

igMetaObject *igGeometry::_Meta;
igMetaField *igGeometry::k_trigger;
igMetaField *igGeometry::k_renderList;

igGeometry *igGeometry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGeometry *)_Meta->createInstance(pool);
}

igMetaObject *igGeometry::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGeometry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometry::retrieveVTablePointer()
{
    igGeometry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGeometry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometry::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRenderListAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAttrSet::arkRegisterInternal,
        igAttrSet::getClassMeta,
        getClassMetaSafe,
        "igGeometry",
        sizeof(igGeometry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igGeometry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_renderList" };
    static igMetaField **enumStorage[] = { &k_renderList };
    static int offsets[] = { 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getMetaField("_trigger");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igBoolMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(1);
        metaField->_externalEnumStorage = &k_trigger;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igRenderListAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igGeometry::arkRegisterUser()
{
    userRegister();
}
}
}
