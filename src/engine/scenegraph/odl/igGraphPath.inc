namespace Gap {
namespace Sg {

igGraphPath *igGraphPath::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGraphPath *)_Meta->createInstance(pool);
}

igMetaObject *igGraphPath::_Meta;
igMetaField *igGraphPath::k_path;
igMetaField *igGraphPath::k_center;
igMetaField *igGraphPath::k_length;

igMetaObject *igGraphPath::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGraphPath::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGraphPath::retrieveVTablePointer()
{
    igGraphPath temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igGraphPath::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGraphPath::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNodeList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igGraphPath",
        sizeof(igGraphPath),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGraphPath::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_path", "_center", "_length" };
    static igMetaField **enumStorage[] = { &k_path, &k_center, &k_length };
    static int offsets[] = { 8, 12, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_construct = 1;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
