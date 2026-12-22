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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVectorMorphing::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVectorMorphing::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igVectorMorphing",
        sizeof(igVectorMorphing),
        retrieveVTablePointer,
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
