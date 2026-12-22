namespace Gap {
namespace Core {

int igEnumMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;
    int named;
    int scanned;

    consumed = 0;
    scanned = sscanf(strVal, "%d%n", (int *)dstMem, &consumed);
    if (((scanned == 0) || (scanned == -1)) && (strVal != 0)) {
        if (g_resultSuccess == ((igMetaEnum *)(getMetaEnum()))->getEnumValue(strVal, named)) {
            *(int *)dstMem = named;
            consumed = strlen(strVal);
        }
    }
    return consumed;
}

igStringRef igEnumMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    return ((igMetaEnum *)(getMetaEnum()))->getEnumName(*(const int *)srcMem);
}

igEnumMetaField::igEnumMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igEnumMetaField;
}

igEnumMetaField::igEnumMetaField()
{
}

igEnumMetaField::igEnumMetaField(const igEnumMetaField &other) : igMetaField(other)
{
}

void igEnumMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

unsigned short igEnumMetaField::computeSize()
{
    return 4;
}

int igEnumMetaField::computeRequiredAlignment()
{
    return 4;
}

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
        _Handler = _instantiateFromPool((igMemoryPoolView *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    }
    return _Handler;
}
}
}

