namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoAI::_Meta;
igMetaField *beModelCtrlInfoAI::k_seqName;
igMetaField *beModelCtrlInfoAI::k_mapNo;
igMetaField *beModelCtrlInfoAI::k_worldPos;
igMetaField *beModelCtrlInfoAI::k_hStatus;
igMetaField *beModelCtrlInfoAI::k_hCount;

beModelCtrlInfoAI *beModelCtrlInfoAI::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlInfoAI *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlInfoAI::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlInfoAI::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoAI::retrieveVTablePointer()
{
    beModelCtrlInfoAI temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoAI::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoAI::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoAI",
        sizeof(beModelCtrlInfoAI),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoAI::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_seqName", "_mapNo", "_worldPos", "_hStatus", "_hCount" };
    static igMetaField **enumStorage[] = { &k_seqName, &k_mapNo, &k_worldPos, &k_hStatus, &k_hCount };
    static int offsets[] = { 8, 12, 16, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

