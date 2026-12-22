namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrlNode::_Meta;
igMetaField *beMeterCtrlNode::k_isMeter;
igMetaField *beMeterCtrlNode::k_timeList;
igMetaField *beMeterCtrlNode::k_numberOffset;

igMetaObject *beMeterCtrlNode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMeterCtrlNode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMeterCtrlNode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLongList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "beMeterCtrlNode",
        sizeof(beMeterCtrlNode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void beMeterCtrlNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_isMeter", "_timeList", "_numberOffset" };
    static igMetaField **enumStorage[] = { &k_isMeter, &k_timeList, &k_numberOffset };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igLongList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beMeterCtrlNode::arkRegisterUser()
{
    beMeterCtrlNode::userRegister();
}
}
}

