namespace Gap {
namespace Bec {

igMetaObject *beActionStarterData2::_Meta;
igMetaField *beActionStarterData2::k_rotation;

igMetaObject *beActionStarterData2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarterData2::retrieveVTablePointer()
{
    beActionStarterData2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beActionStarterData2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beActionStarterData2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beActionStarterData::arkRegisterInternal,
        Gap::Bec::beActionStarterData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beActionStarterData2",
        sizeof(beActionStarterData2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beActionStarterData2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_rotation" };
    static igMetaField **enumStorage[] = { &k_rotation };
    static int offsets[] = { 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

