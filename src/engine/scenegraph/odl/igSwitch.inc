namespace Gap {
namespace Sg {

igSwitch *igSwitch::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igSwitch *)_Meta->createInstance(pool);
}

igMetaObject *igSwitch::_Meta;
igMetaField *igSwitch::k_childMask;

igMetaObject *igSwitch::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSwitch::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSwitch::retrieveVTablePointer()
{
    igSwitch temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSwitch::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSwitch::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBitMask::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igSwitch",
        sizeof(igSwitch),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSwitch::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_childMask" };
    static igMetaField **enumStorage[] = { &k_childMask };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igBitMask::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
