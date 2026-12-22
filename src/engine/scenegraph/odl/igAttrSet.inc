namespace Gap {
namespace Sg {

igMetaObject *igAttrSet::_Meta;
igMetaField *igAttrSet::k_attributes;
igMetaField *igAttrSet::k_trigger;

igAttrSet *igAttrSet::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAttrSet *)_Meta->createInstance(pool);
}

igMetaObject *igAttrSet::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttrSet::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrSet::retrieveVTablePointer()
{
    igAttrSet temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igAttrSet::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrSet::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igAttrSet",
        sizeof(igAttrSet),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAttrSet::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_attributes", "_trigger" };
    static igMetaField **enumStorage[] = { &k_attributes, &k_trigger };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
        metaField->_shallowCopyMethod = igMetaField::kCopyByValueShallow;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
