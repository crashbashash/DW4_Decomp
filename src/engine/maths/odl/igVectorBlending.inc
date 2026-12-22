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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVectorBlending::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVectorBlending::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igVectorBlending",
        sizeof(igVectorBlending),
        retrieveVTablePointer,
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
