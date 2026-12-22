namespace Gap {
namespace Sg {

igMetaObject *igLightSet::_Meta;
igMetaField *igLightSet::k_lights;

igMetaObject *igLightSet::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLightSet::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightSet::retrieveVTablePointer()
{
    igLightSet temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igLightSet::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightSet::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igNode::arkRegisterInternal,
        igNode::getClassMeta,
        getClassMetaSafe,
        "igLightSet",
        sizeof(igLightSet),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLightSet::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_lights" };
    static igMetaField **enumStorage[] = { &k_lights };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igLightList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
        metaField->_shallowCopyMethod = igMetaField::kCopyByValueShallow;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

