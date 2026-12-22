namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemWaza::_Meta;
igMetaField *beNDMWItemWaza::k_baseNo;

beNDMWItemWaza *beNDMWItemWaza::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemWaza *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemWaza::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemWaza::retrieveVTablePointer()
{
    beNDMWItemWaza temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemWaza::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemWaza::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemBase::arkRegisterInternal,
        beNDMWItemBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemWaza",
        sizeof(beNDMWItemWaza),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemWaza::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_baseNo" };
    static igMetaField **enumStorage[] = { &k_baseNo };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

