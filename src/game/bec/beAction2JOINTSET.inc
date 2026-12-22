namespace Gap {
namespace Bec {

igMetaObject *beAction2JOINTSET::_Meta;
igMetaField *beAction2JOINTSET::k_startTime;
igMetaField *beAction2JOINTSET::k_endTime;
igMetaField *beAction2JOINTSET::k_loopMode;

igMetaObject *beAction2JOINTSET::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2JOINTSET::retrieveVTablePointer()
{
    beAction2JOINTSET temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beAction2JOINTSET::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beAction2JOINTSET::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beAction2JOINTSET",
        sizeof(beAction2JOINTSET),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beAction2JOINTSET::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_endTime", "_loopMode" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_endTime, &k_loopMode };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

