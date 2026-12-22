namespace Gap {
namespace Core {

igMetaObject *igPsx2LongTimer::_Meta;

igMetaObject *igPsx2LongTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2LongTimer::retrieveVTablePointer()
{
    igPsx2LongTimer temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2LongTimer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2LongTimer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igLongTimer::arkRegisterInternal,
        Gap::Core::igLongTimer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2LongTimer",
        sizeof(igPsx2LongTimer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        (igMetaObjectCallback)Gap::Core::igPsx2LongTimer::arkRegisterUser,
        0
    );
}

void igPsx2LongTimer::arkRegisterUser() {
    userRegister();
}
}
}

