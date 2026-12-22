namespace Gap {
namespace Bec {

igMetaObject *beAction2MOTIONSET::_Meta;
igMetaField *beAction2MOTIONSET::k_hokanMode;
igMetaField *beAction2MOTIONSET::k_hokanTime;
igMetaField *beAction2MOTIONSET::k_loopMode;

igMetaObject *beAction2MOTIONSET::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2MOTIONSET::retrieveVTablePointer()
{
    beAction2MOTIONSET temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beAction2MOTIONSET::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beAction2MOTIONSET::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beAction2MOTIONSET",
        sizeof(beAction2MOTIONSET),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beAction2MOTIONSET::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_hokanMode", "_hokanTime", "_loopMode" };
    static igMetaField **enumStorage[] = { &k_hokanMode, &k_hokanTime, &k_loopMode };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

