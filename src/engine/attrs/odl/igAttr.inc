namespace Gap {
namespace Attrs {

igMetaObject *igAttr::_Meta;
igMetaField *igAttr::k_cachedUnitID;
igMetaField *igAttr::k_cachedAttrIndex;

igMetaObject *igAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAttr",
        sizeof(igAttr),
        0,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_cachedUnitID", "_cachedAttrIndex" };
    static igMetaField **enumStorage[] = { &k_cachedUnitID, &k_cachedAttrIndex };
    static int offsets[] = { 10, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igAttr::arkRegisterUser()
{
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}
}
}
