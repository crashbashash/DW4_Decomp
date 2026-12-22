namespace Gap {
namespace Core {

igMetaObject *igMetaObject::_Meta;
igMetaField *igMetaObject::k_id;
igMetaField *igMetaObject::k_index;
igMetaField *igMetaObject::k_majorVersion;
igMetaField *igMetaObject::k_minorVersion;
igMetaField *igMetaObject::k_volatile;
igMetaField *igMetaObject::k_persistent;
igMetaField *igMetaObject::k_abstractState;
igMetaField *igMetaObject::k_name;
igMetaField *igMetaObject::k_runTimeSize;
igMetaField *igMetaObject::k_validity;
igMetaField *igMetaObject::k_metaFields;
igMetaField *igMetaObject::k_instanceCount;
igMetaField *igMetaObject::k_instances;
igMetaField *igMetaObject::k_children;
igMetaField *igMetaObject::k_parent;
igMetaField *igMetaObject::k_abstractProxy;
igMetaField *igMetaObject::k_writeProxy;
igMetaField *igMetaObject::k_templateObject;
igMetaField *igMetaObject::k_sizeofSize;
igMetaField *igMetaObject::k_setupFunction;
igMetaField *igMetaObject::k_cleanupFunction;
igMetaField *igMetaObject::k_getMetaObjectFunction;
igMetaField *igMetaObject::k_requiredAlignment;
igMetaField *igMetaObject::k_vTablePointer;
igMetaField *igMetaObject::k_poolName;

igMetaObject *igMetaObject::_instantiateFromPool(igMemoryPool *pool)
{
    igMetaObject *metaObject;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        metaObject = (igMetaObject *)_Meta->createInstance(pool);
    } else {
        metaObject = new (0, pool) igMetaObject(true);
        metaObject->initDefaults();
        metaObject->userConstruct(0);
    }
    return metaObject;
}

igObject *igMetaObject::cloneViaMetadata(int copyMode)
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0) igMetaObject(*this);
}

igMetaObject *igMetaObject::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMetaObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaObject::retrieveVTablePointer()
{
    igMetaObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMetaObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaObject::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { __internalObjectList::arkRegister, __internalNonRefCountedObjectList::arkRegister, igObject::arkRegister, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMetaObject",
        sizeof(igMetaObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMetaObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_id", "_index", "_majorVersion", "_minorVersion", "_volatile", "_persistent", "_abstractState", "_name", "_runTimeSize", "_validity", "_metaFields", "_instanceCount", "_instances", "_children", "_parent", "_abstractProxy", "_writeProxy", "_templateObject", "_sizeofSize", "_setupFunction", "_cleanupFunction", "_getMetaObjectFunction", "_requiredAlignment", "_vTablePointer", "_poolName" };
    static igMetaField **enumStorage[] = { &k_id, &k_index, &k_majorVersion, &k_minorVersion, &k_volatile, &k_persistent, &k_abstractState, &k_name, &k_runTimeSize, &k_validity, &k_metaFields, &k_instanceCount, &k_instances, &k_children, &k_parent, &k_abstractProxy, &k_writeProxy, &k_templateObject, &k_sizeofSize, &k_setupFunction, &k_cleanupFunction, &k_getMetaObjectFunction, &k_requiredAlignment, &k_vTablePointer, &k_poolName };
    static int offsets[] = { 8, 12, 16, 20, 24, 25, 26, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 25);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(0);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = __internalObjectList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_destruct = 1;
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = __internalNonRefCountedObjectList::getClassTypeLazy();
        metaField->_destruct = 1;
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = __internalNonRefCountedObjectList::getClassTypeLazy();
        metaField->_destruct = 1;
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igObject::getClassMeta();
        metaField->_destruct = 1;
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_persistent = 0;
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->setDefault(4);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

igMetaObject *igMetaFieldInfo::_Meta;

igMetaEnum *igMetaField::ResetType_Meta;

igMetaFieldInfo *igMetaFieldInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMetaFieldInfo *)_Meta->createInstance(pool);
}
}
}

