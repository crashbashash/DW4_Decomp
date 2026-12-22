namespace Gap {
namespace Attrs {

igMetaObject *igMultiPassStateAttr::_Meta;
igMetaField *igMultiPassStateAttr::k_numPasses;

igMultiPassStateAttr *igMultiPassStateAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMultiPassStateAttr *)_Meta->createInstance(pool);
}

igMetaObject *igMultiPassStateAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMultiPassStateAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMultiPassStateAttr::retrieveVTablePointer()
{
    igMultiPassStateAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMultiPassStateAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMultiPassStateAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igMultiPassStateAttr",
        sizeof(igMultiPassStateAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMultiPassStateAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_numPasses" };
    static igMetaField **enumStorage[] = { &k_numPasses };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

