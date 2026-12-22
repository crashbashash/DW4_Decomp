namespace Gap {
namespace Bec {

igMetaObject *beAction2Data::_Meta;
igMetaField *beAction2Data::k_comList;

igMetaObject *beAction2Data::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beAction2Data::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2Data::retrieveVTablePointer()
{
    beAction2Data temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2Data::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2Data::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAction2Data",
        sizeof(beAction2Data),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beAction2Data::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_comList" };
    static igMetaField **enumStorage[] = { &k_comList };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beAction2::MsgAction_Meta;

igMetaEnum *beAction2::getMsgActionMetaEnum()
{
    static const char *names[] = { "ISCOMEND", "ISRUN", "GETNAMELIST", "GETAPPEARANCELIST", "GETBONEMATRIX", "ONFREEZE", "OFFREEZE" };
    static int values[] = { ISCOMEND, ISRUN, GETNAMELIST, GETAPPEARANCELIST, GETBONEMATRIX, ONFREEZE, OFFREEZE };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 7);
    return MsgAction_Meta;
}
}
}

