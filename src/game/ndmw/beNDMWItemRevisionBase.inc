namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemRevisionBase::_Meta;
igMetaField *beNDMWItemRevisionBase::k_revision;

igMetaObject *beNDMWItemRevisionBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWItemRevisionBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemRevisionBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWItemBase::arkRegisterInternal,
        beNDMWItemBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemRevisionBase",
        sizeof(beNDMWItemRevisionBase),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemRevisionBase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_revision" };
    static igMetaField **enumStorage[] = { &k_revision };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

