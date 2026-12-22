namespace Gap {
namespace Core {

void igErrorHandler::userRegister()
{
    getErrorHandler();
}

bool igErrorHandler::_Unregistered;
igErrorHandler *igErrorHandler::_Handler;

void igErrorHandler::userUnregister()
{
    if (_Handler != 0) {
        _Handler->release();
    }
    _Handler = 0;
    _Unregistered = true;
}

/* The engine's handler, made on first use while the class is registered. */
igErrorHandler *igErrorHandler::getErrorHandler()
{
    if (_Handler == 0 && _Meta != 0 && !_Unregistered) {
        _Handler = _instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    }
    return _Handler;
}
}
}
