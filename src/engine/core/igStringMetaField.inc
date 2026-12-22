namespace Gap {
namespace Core {

igMetaObject *igStringMetaField::_Meta;
igStringMetaField *igStringMetaField::_MetaField;
igMetaField *igStringMetaField::k_shallowCopyMethod;
igMetaField *igStringMetaField::k_destruct;
igMetaField *igStringMetaField::k_refCounted;

/* Factory for an igStringMetaField (60-byte instance). Once the object system is live, ensure the
 * class is registered and let its MetaObject create the instance with the given allocator. Before
 * that, allocate by hand, construct in place (second argument 1 is the flag retail passes) and run
 * the post-construction hooks, vfunc_09 then vfunc_07(0). */
igStringMetaField *igStringMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igStringMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igStringMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igStringMetaField(true);
        field->initDefaults();
        field->userConstruct(0);
    }
    return field;
}

igObject *igStringMetaField::cloneViaMetadata(int copyMode)
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0) igStringMetaField(*this);
}

igMetaObject *igStringMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringMetaField::retrieveVTablePointer()
{
    igStringMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStringMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStringMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igRefMetaField::arkRegisterInternal,
        igRefMetaField::getClassMeta,
        getClassMetaSafe,
        "igStringMetaField",
        sizeof(igStringMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

igMetaObject *igRefMetaField::_Meta;
igRefMetaField *igRefMetaField::_MetaField;
igMetaField *igRefMetaField::k_construct;
igMetaField *igRefMetaField::k_destruct;

void igStringMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_refCounted" };
    static igMetaField **enumStorage[] = { &k_refCounted };
    static int offsets[] = { 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getMetaField("_shallowCopyMethod");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igCharMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(2);
        metaField->_externalEnumStorage = &k_shallowCopyMethod;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getMetaField("_destruct");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igBoolMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(1);
        metaField->_externalEnumStorage = &k_destruct;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igStringMetaField::arkRegisterMetaValidate()
{
    igStringMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igStringMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField = _MetaField;
        if (metaField != 0) {
            getMetaFieldTypes()->append(metaField);
            {
                igObject *held = _MetaField;
                held->release();
            }
            _MetaField->_internalIndex = (short)(getMetaFieldTypes()->_count - 1);
            _MetaField->validate();
        }
    }
}

igStringMetaField *igStringMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

