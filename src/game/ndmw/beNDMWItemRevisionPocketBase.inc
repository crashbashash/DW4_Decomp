namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemRevisionPocketBase::_Meta;
igMetaField *beNDMWItemRevisionPocketBase::k_pocket;

igMetaObject *beNDMWItemRevisionPocketBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWItemRevisionPocketBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemRevisionPocketBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWItemRevisionBase::arkRegisterInternal,
        beNDMWItemRevisionBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemRevisionPocketBase",
        sizeof(beNDMWItemRevisionPocketBase),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemRevisionPocketBase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_pocket" };
    static igMetaField **enumStorage[] = { &k_pocket };
    static int offsets[] = { 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

