namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrlNode::_Meta;
igMetaField *beMeterCtrlNode::k_isMeter;
igMetaField *beMeterCtrlNode::k_timeList;
igMetaField *beMeterCtrlNode::k_numberOffset;

igMetaObject *beMeterCtrlNode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMeterCtrlNode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMeterCtrlNode::retrieveVTablePointer()
{
    beMeterCtrlNode temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMeterCtrlNode::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMeterCtrlNode::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igLongList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGroup::arkRegisterInternal,
        Gap::Sg::igGroup::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMeterCtrlNode",
        sizeof(beMeterCtrlNode),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beMeterCtrlNode_StaticInitCallback,
        regFunctions
    );
}

void beMeterCtrlNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_isMeter", "_timeList", "_numberOffset" };
    static igMetaField **enumStorage[] = { &k_isMeter, &k_timeList, &k_numberOffset };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igLongList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beMeterCtrlNode_StaticInitCallback(void)
{
    Gap::Bec::beMeterCtrlNode::userRegister();
}

