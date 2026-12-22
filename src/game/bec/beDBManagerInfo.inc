namespace Gap {
namespace Bec {

igMetaObject *beDBManagerInfo::_Meta;
igMetaField *beDBManagerInfo::k_dataBase;

igMetaObject *beDBManagerInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDBManagerInfo::retrieveVTablePointer()
{
    beDBManagerInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beDBManagerInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDBManagerInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDataBase::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beDBManagerInfo",
        sizeof(beDBManagerInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDBManagerInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataBase" };
    static igMetaField **enumStorage[] = { &k_dataBase };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beDBManager::MsgAction_Meta;

igMetaEnum *beDBManager::getMsgActionMetaEnum()
{
    static const char *names[] = { "GETDATABASE" };
    static int values[] = { GETDATABASE };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 1);
    return MsgAction_Meta;
}
}
}

