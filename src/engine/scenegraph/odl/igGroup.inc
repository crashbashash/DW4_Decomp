namespace Gap {
namespace Sg {

igGroup *igGroup::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGroup *)_Meta->createInstance(pool);
}

igMetaObject *igGroup::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGroup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGroup::retrieveVTablePointer()
{
    igGroup temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGroup::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGroup::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNodeList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNode::arkRegisterInternal,
        igNode::getClassMeta,
        getClassMetaSafe,
        "igGroup",
        sizeof(igGroup),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGroup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_childList" };
    static igMetaField **enumStorage[] = { &k_childList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_resetMethod = 3;
        metaField->_construct = 1;
        metaField->_deepCopyMethod = 0;
        metaField->_shallowCopyMethod = 2;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
