namespace Gap {
namespace Bec {

igMetaObject *beMovieInfo::_Meta;

igMetaObject *beMovieInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMovieInfo::retrieveVTablePointer()
{
    beMovieInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMovieInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMovieInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMovieInfo",
        sizeof(beMovieInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

