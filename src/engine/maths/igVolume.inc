namespace Gap {
namespace Math {

igMetaObject *igVolume::_Meta;
}
}

void MathsLibrary_MarkRegistered(void) {
    if (g_MathsLibrary_registered == 0) {
        g_MathsLibrary_registered = 1;
        Gap::Math::igVectorMorphing::arkRegister();
        Gap::Math::igVectorBlending::arkRegister();
        registerMultiplyAlignedFunction();
    }
}

namespace Gap {
namespace Math {

igMetaObject *igVolume::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVolume::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    igMetaObject_AddExitCallback((int)&arkUnregisterUser);
}

void igVolume::arkRegisterUser()
{
    userRegister();
    igMetaObject_AddRegistrationCallback((int)&registerClass);
}

void igVolume::arkUnregisterUser()
{
    userUnregister();
}
}
}
