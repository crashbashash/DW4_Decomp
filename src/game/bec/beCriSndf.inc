namespace Gap {
namespace Bec {

igMetaObject *beCriSndf::_Meta;
igMetaField *beCriSndf::k_req;
igMetaField *beCriSndf::k_seq;
igMetaField *beCriSndf::k_isPlaying;

beCriSndf *beCriSndf::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beCriSndf *)_Meta->createInstance(pool);
}

igMetaObject *beCriSndf::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCriSndf::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriSndf::retrieveVTablePointer()
{
    beCriSndf temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriSndf::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriSndf::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beCriSndf",
        sizeof(beCriSndf),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beCriSndf::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_req", "_seq", "_isPlaying" };
    static igMetaField **enumStorage[] = { &k_req, &k_seq, &k_isPlaying };
    static int offsets[] = { 8, 16, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

