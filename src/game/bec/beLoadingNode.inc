namespace Gap {
namespace Bec {

igMetaObject *beLoadingNode::_Meta;
igMetaField *beLoadingNode::k_lockTime;
igMetaField *beLoadingNode::k_playLimitTime;

igMetaObject *beLoadingNode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLoadingNode::retrieveVTablePointer()
{
    beLoadingNode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLoadingNode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLoadingNode::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNodeAnim::arkRegisterInternal,
        beNodeAnim::getClassMeta,
        getClassMetaSafe,
        "beLoadingNode",
        sizeof(beLoadingNode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        beLoadingNode::arkRegisterUser,
        0
    );
}

void beLoadingNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_lockTime", "_playLimitTime" };
    static igMetaField **enumStorage[] = { &k_lockTime, &k_playLimitTime };
    static int offsets[] = { 112, 120 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beLoadingNode::arkRegisterUser()
{
    userRegister();
}
}
}

