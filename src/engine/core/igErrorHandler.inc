namespace Gap {
namespace Core {

igMetaObject *igErrorHandler::_Meta;

igErrorHandler *igErrorHandler::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igErrorHandler *)_Meta->createInstance(pool);
}

igMetaObject *igErrorHandler::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igErrorHandler::retrieveVTablePointer()
{
    igErrorHandler temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igErrorHandler::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igErrorHandler::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igErrorHandler",
        sizeof(igErrorHandler),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igErrorHandler::arkRegisterUser,
        0
    );
}

void igErrorHandler::arkRegisterInitialize()
{
    igMetaObject::registerClassDestructor(igErrorHandler_ExitCallback);
}

void igErrorHandler::arkRegisterUser()
{
    userRegister();
}
}
}

void igErrorHandler_ExitCallback(void) {
    igErrorHandler::userUnregister();
}

