namespace Gap {
namespace Bec {

igMetaEnum *beWeapon::MsgAction_Meta;

igMetaEnum *beWeapon::getMsgActionMetaEnum()
{
    static const char *names[] = { "GENERATE", "REMOVE", "GETINFONAME" };
    static int values[] = { GENERATE, REMOVE, GETINFONAME };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 3);
    return MsgAction_Meta;
}

igMetaObject *beWeapon::_Meta;
igMetaField *beWeapon::k_attachDataList;

beWeapon *beWeapon::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beWeapon *)_Meta->createInstance(pool);
}

igMetaObject *beWeapon::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWeapon::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeapon::retrieveVTablePointer()
{
    beWeapon temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beWeapon::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeapon::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beWeaponAttachDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beWeapon",
        sizeof(beWeapon),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beWeapon::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_attachDataList" };
    static igMetaField **enumStorage[] = { &k_attachDataList };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beWeaponAttachDataList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

