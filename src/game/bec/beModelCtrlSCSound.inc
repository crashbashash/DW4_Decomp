namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlSCSound::_Meta;
igMetaField *beModelCtrlSCSound::k_sndName;
igMetaField *beModelCtrlSCSound::k_sndHandle;

beModelCtrlSCSound *beModelCtrlSCSound::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlSCSound *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlSCSound::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlSCSound::retrieveVTablePointer()
{
    beModelCtrlSCSound temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlSCSound::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlSCSound::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlSubComBase::arkRegisterInternal,
        Gap::Bec::beModelCtrlSubComBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlSCSound",
        sizeof(beModelCtrlSCSound),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSCSound::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_sndName", "_sndHandle" };
    static igMetaField **enumStorage[] = { &k_sndName, &k_sndHandle };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

