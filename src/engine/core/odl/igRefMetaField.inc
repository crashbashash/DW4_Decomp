namespace Gap {
namespace Core {
igMetaObject *igRefMetaField::_Meta;
igRefMetaField *igRefMetaField::_MetaField;
igMetaField *igRefMetaField::k_construct;
igMetaField *igRefMetaField::k_destruct;

igMetaObject *igRefMetaField::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igRefMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRefMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        true,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igRefMetaField",
        sizeof(igRefMetaField),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRefMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_construct", "_destruct" };
    static igMetaField **enumStorage[] = { &k_construct, &k_destruct };
    static int offsets[] = { 52, 53 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igRefMetaField::arkRegisterMetaValidate()
{
    igRefMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igRefMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
}
}
