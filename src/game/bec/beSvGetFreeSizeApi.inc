namespace Gap {
namespace Bec {

igMetaObject *beSvGetFreeSizeApi::_Meta;
igMetaField *beSvGetFreeSizeApi::k_memNeed;
igMetaField *beSvGetFreeSizeApi::k_memCapa;
igMetaField *beSvGetFreeSizeApi::k_fileCapa;

beSvGetFreeSizeApi *beSvGetFreeSizeApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvGetFreeSizeApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvGetFreeSizeApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvGetFreeSizeApi::retrieveVTablePointer()
{
    beSvGetFreeSizeApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvGetFreeSizeApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvGetFreeSizeApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvGetFreeSizeApi",
        sizeof(beSvGetFreeSizeApi),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvGetFreeSizeApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_memNeed", "_memCapa", "_fileCapa" };
    static igMetaField **enumStorage[] = { &k_memNeed, &k_memCapa, &k_fileCapa };
    static int offsets[] = { 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

