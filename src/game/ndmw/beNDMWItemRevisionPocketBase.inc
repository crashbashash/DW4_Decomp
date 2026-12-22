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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemRevisionPocketBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWItemRevisionBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemRevisionBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_pocket" };
    static igMetaField **enumStorage[] = { &k_pocket };
    static int offsets[] = { 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

