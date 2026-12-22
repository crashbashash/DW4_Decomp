namespace Gap {
namespace Core {

igMetaObject *igMetaFieldInfo::_Meta;

igMetaFieldInfo *igMetaFieldInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMetaFieldInfo *)_Meta->createInstance(pool);
}

igMetaObject *igMetaFieldInfo::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaFieldInfo::retrieveVTablePointer()
{
    igMetaFieldInfo temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igMetaFieldInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaFieldInfo::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igMetaFieldInfo",
        sizeof(igMetaFieldInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
