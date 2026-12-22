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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemRevisionBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWItemBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_revision" };
    static igMetaField **enumStorage[] = { &k_revision };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

