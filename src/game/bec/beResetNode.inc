namespace Gap {
namespace Bec {

igMetaObject *beResetNode::_Meta;
igMetaField *beResetNode::k_isResetTime;
igMetaField *beResetNode::k_isResetRotAndScale;

igMetaObject *beResetNode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beResetNode::retrieveVTablePointer()
{
    beResetNode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beResetNode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beResetNode::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "beResetNode",
        sizeof(beResetNode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void beResetNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isResetTime", "_isResetRotAndScale" };
    static igMetaField **enumStorage[] = { &k_isResetTime, &k_isResetRotAndScale };
    static int offsets[] = { 32, 33 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beResetNode::arkRegisterUser()
{
    userRegister();
}
}
}

