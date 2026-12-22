namespace Gap {
namespace Gfx {

igMetaObject *igBlendEquationExt::_Meta;
igMetaField *igBlendEquationExt::k_equation;

igMetaObject *igBlendEquationExt::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBlendEquationExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igBlendEquationExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendEquationExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igBlendEquationExt",
        sizeof(igBlendEquationExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBlendEquationExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_equation" };
    static igMetaField **enumStorage[] = { &k_equation };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igMetaEnum_GetEmpty;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2BlendEquationExt::getClassMetaSafe;
}
}
}
