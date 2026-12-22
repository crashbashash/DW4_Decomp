namespace Gap {
namespace Math {

igMetaObject *igVectorMorphing::_Meta;

igMetaObject *igVectorMorphing::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVectorMorphing::retrieveVTablePointer()
{
    igVectorMorphing temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVectorMorphing::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVectorMorphing::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVectorMorphing",
        sizeof(igVectorMorphing),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        arkRegisterUser,
        0
    );
}

void igVectorMorphing::arkRegisterUser()
{
    userRegister();
}
}
}
