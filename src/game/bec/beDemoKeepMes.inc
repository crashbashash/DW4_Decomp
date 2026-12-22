namespace Gap {
namespace Bec {

igMetaObject *beDemoKeepMes::_Meta;
igMetaField *beDemoKeepMes::k_kind;
igMetaField *beDemoKeepMes::k_sendTime;
igMetaField *beDemoKeepMes::k_groupName;
igMetaField *beDemoKeepMes::k_infoName;
igMetaField *beDemoKeepMes::k_ramNo;
igMetaField *beDemoKeepMes::k_message;
igMetaField *beDemoKeepMes::k_mesParam;

beDemoKeepMes *beDemoKeepMes::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDemoKeepMes *)_Meta->createInstance(pool);
}

igMetaObject *beDemoKeepMes::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDemoKeepMes::retrieveVTablePointer()
{
    beDemoKeepMes temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDemoKeepMes::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDemoKeepMes::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beDemoKeepMes",
        sizeof(beDemoKeepMes),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beDemoKeepMes::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_kind", "_sendTime", "_groupName", "_infoName", "_ramNo", "_message", "_mesParam" };
    static igMetaField **enumStorage[] = { &k_kind, &k_sendTime, &k_groupName, &k_infoName, &k_ramNo, &k_message, &k_mesParam };
    static int offsets[] = { 8, 16, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

