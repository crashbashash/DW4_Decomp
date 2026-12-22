namespace Gap {
namespace Math {

igMetaObject *igVectorBlending::_Meta;

igMetaObject *igVectorBlending::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVectorBlending::retrieveVTablePointer()
{
    igVectorBlending temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVectorBlending::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVectorBlending::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVectorBlending",
        sizeof(igVectorBlending),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        arkRegisterUser,
        0
    );
}

void igVectorBlending::arkRegisterUser()
{
    userRegister();
}
}
}
