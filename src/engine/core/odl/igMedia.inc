namespace Gap {
namespace Core {

igMetaObject *igMedia::_Meta;

igMetaObject *igMedia::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMedia::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMedia::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMedia::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMedia",
        sizeof(igMedia),
        0,
        &arkRegisterInitialize,
        igMedia::arkRegisterUser,
        0
    );
}

void igMedia::arkRegisterInitialize()
{
    _Meta->_abstractProxy = igPsx2Media::getClassMetaSafe;
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igMedia::arkRegisterUser() {
    userRegister();
}

void igMedia::_classDestructor() {
    userUnregister();
}
}
}
