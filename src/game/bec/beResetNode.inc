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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beResetNode::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beResetNode::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGroup::arkRegisterInternal,
        Gap::Sg::igGroup::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beResetNode",
        sizeof(beResetNode),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beResetNode_StaticInitCallback,
        0
    );
}

void beResetNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isResetTime", "_isResetRotAndScale" };
    static igMetaField **enumStorage[] = { &k_isResetTime, &k_isResetRotAndScale };
    static int offsets[] = { 32, 33 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beResetNode_StaticInitCallback(void)
{
    beResetNode_RegisterTraversal();
}

