namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemInstant::_Meta;
igMetaField *beNDMWItemInstant::k_value;

beNDMWItemInstant *beNDMWItemInstant::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemInstant *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemInstant::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemInstant::retrieveVTablePointer()
{
    beNDMWItemInstant temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemInstant::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemInstant::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemBase::arkRegisterInternal,
        beNDMWItemBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemInstant",
        sizeof(beNDMWItemInstant),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemInstant::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_value" };
    static igMetaField **enumStorage[] = { &k_value };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

