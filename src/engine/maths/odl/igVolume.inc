namespace Gap {
namespace Math {

igMetaObject *igVolume::_Meta;
}
}

void MathsLibrary_MarkRegistered(void) {
    if (g_MathsLibrary_registered == 0) {
        g_MathsLibrary_registered = 1;
        igVectorMorphing::arkRegister();
        igVectorBlending::arkRegister();
        registerMultiplyAlignedFunction();
    }
}

namespace Gap {
namespace Math {

igMetaObject *igVolume::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVolume::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igVolume::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVolume::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igVolume",
        sizeof(igVolume),
        0,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igVolume::arkRegisterInitialize()
{
    igMetaObject::registerClassDestructor(arkUnregisterUser);
}

void igVolume::arkRegisterUser()
{
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igVolume::arkUnregisterUser()
{
    userUnregister();
}
}
}
