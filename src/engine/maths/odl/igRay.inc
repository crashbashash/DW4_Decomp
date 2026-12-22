namespace Gap {
namespace Math {

igMetaObject *igRay::_Meta;
igMetaField *igRay::k_pos;
igMetaField *igRay::k_dir;
igMetaField *igRay::k_len;

igRay *igRay::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRay *)_Meta->createInstance(pool);
}

igMetaObject *igRay::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRay::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRay::retrieveVTablePointer()
{
    igRay temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRay::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRay::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRay",
        sizeof(igRay),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igRay::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_pos", "_dir", "_len" };
    static igMetaField **enumStorage[] = { &k_pos, &k_dir, &k_len };
    static int offsets[] = { 8, 20, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, 1.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
