namespace Gap {
namespace Bec {

igMetaObject *beGeneraterItemDataOne::_Meta;
igMetaField *beGeneraterItemDataOne::k_id;
igMetaField *beGeneraterItemDataOne::k_rank;
igMetaField *beGeneraterItemDataOne::k_rate;

igMetaObject *beGeneraterItemDataOne::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterItemDataOne::retrieveVTablePointer()
{
    beGeneraterItemDataOne temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterItemDataOne::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterItemDataOne::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beGeneraterItemDataOne",
        sizeof(beGeneraterItemDataOne),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beGeneraterItemDataOne::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_id", "_rank", "_rate" };
    static igMetaField **enumStorage[] = { &k_id, &k_rank, &k_rate };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beGenerater::MsgAction_Meta;

igMetaEnum *beGenerater::getMsgActionMetaEnum()
{
    static const char *names[] = { "START", "STOP", "STOPREVERS", "RESET", "RESTART", "PERFECTDROP", "ONFREEZE", "OFFREEZE" };
    static int values[] = { START, STOP, STOPREVERS, RESET, RESTART, PERFECTDROP, ONFREEZE, OFFREEZE };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 8);
    return MsgAction_Meta;
}
}
}

