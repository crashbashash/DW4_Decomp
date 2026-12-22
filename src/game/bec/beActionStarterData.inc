namespace Gap {
namespace Bec {

igMetaObject *beActionStarterData::_Meta;
igMetaField *beActionStarterData::k_message;
igMetaField *beActionStarterData::k_delay;
igMetaField *beActionStarterData::k_offset;
igMetaField *beActionStarterData::k_isSeqDead;
igMetaField *beActionStarterData::k_isPositionLock;

igMetaObject *beActionStarterData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarterData::retrieveVTablePointer()
{
    beActionStarterData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beActionStarterData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beActionStarterData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beActionStarterData",
        sizeof(beActionStarterData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beActionStarterData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_message", "_delay", "_offset", "_isSeqDead", "_isPositionLock" };
    static igMetaField **enumStorage[] = { &k_message, &k_delay, &k_offset, &k_isSeqDead, &k_isPositionLock };
    static int offsets[] = { 12, 16, 20, 32, 33 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

