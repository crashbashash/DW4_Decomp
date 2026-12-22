namespace Gap {
namespace Sg {

igTransform *igTransform::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTransform *)_Meta->createInstance(pool);
}

igMetaObject *igTransform::_Meta;
igMetaField *igTransform::k_m;
igMetaField *igTransform::k_target;
igMetaField *igTransform::k_mvm;
igMetaField *igTransform::k_transformInput;

igMetaObject *igTransform::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTransform::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransform::retrieveVTablePointer()
{
    igTransform temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransform::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransform::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualAttribute::arkRegister, (igDeferredFunctionPtr)igTransformSource::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igTransform",
        sizeof(igTransform),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTransform::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_m", "_target", "_mvm", "_transformInput" };
    static igMetaField **enumStorage[] = { &k_m, &k_target, &k_mvm, &k_transformInput };
    static int offsets[] = { 32, 96, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                          igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVisualAttribute::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igTransformSource::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
