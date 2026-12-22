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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beLoadingNode::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beLoadingNode::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNodeAnim::arkRegisterInternal,
        Gap::Bec::beNodeAnim::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beLoadingNode",
        sizeof(beLoadingNode),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::Bec::beLoadingNode::arkRegisterUser,
        0
    );
}

void beLoadingNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_lockTime", "_playLimitTime" };
    static igMetaField **enumStorage[] = { &k_lockTime, &k_playLimitTime };
    static int offsets[] = { 112, 120 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void beLoadingNode::arkRegisterUser()
{
    userRegister();
}
}
}

