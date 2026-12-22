namespace Gap {
namespace Core {

igMetaObject *igErrorHandler::_Meta;
}
}

int igErrorHandler_Create(int allocator) {
    Gap::Core::igErrorHandler::arkRegister();
    return (int)igMetaObject_CreateInstance(Gap::Core::igErrorHandler::getClassMeta(), (igMemoryPoolView *)allocator);
}

namespace Gap {
namespace Core {

igMetaObject *igErrorHandler::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igErrorHandler::retrieveVTablePointer()
{
    igErrorHandler temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igErrorHandler::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igErrorHandler::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igErrorHandler",
        sizeof(igErrorHandler),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::Core::igErrorHandler::arkRegisterUser,
        0
    );
}

void igErrorHandler::arkRegisterInitialize()
{
    igMetaObject_AddExitCallback((int)igErrorHandler_ExitCallback);
}

void igErrorHandler::arkRegisterUser()
{
    userRegister();
}
}
}

void igErrorHandler_ExitCallback(void) {
    Gap::Core::igErrorHandler::userUnregister();
}

