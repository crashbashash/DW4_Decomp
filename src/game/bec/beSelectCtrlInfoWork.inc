namespace Gap {
namespace Bec {

igMetaObject *beSelectCtrlInfoWork::_Meta;
igMetaField *beSelectCtrlInfoWork::k_offsetPos;
igMetaField *beSelectCtrlInfoWork::k_selectMax;
igMetaField *beSelectCtrlInfoWork::k_isCancel;
igMetaField *beSelectCtrlInfoWork::k_svSeqName;
igMetaField *beSelectCtrlInfoWork::k_decideList;

beSelectCtrlInfoWork *beSelectCtrlInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSelectCtrlInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beSelectCtrlInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSelectCtrlInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSelectCtrlInfoWork::retrieveVTablePointer()
{
    beSelectCtrlInfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSelectCtrlInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSelectCtrlInfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBoolList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beSelectCtrlInfoWork",
        sizeof(beSelectCtrlInfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSelectCtrlInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_offsetPos", "_selectMax", "_isCancel", "_svSeqName", "_decideList" };
    static igMetaField **enumStorage[] = { &k_offsetPos, &k_selectMax, &k_isCancel, &k_svSeqName, &k_decideList };
    static int offsets[] = { 8, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beSelectCtrl::MsgAction_Meta;

igMetaEnum *beSelectCtrl::getMsgActionMetaEnum()
{
    static const char *names[] = { "GENERATE", "ISEND", "GETSELECT", "ISSELECTNOW", "FO2TOP", "ISFO2TOP", "REMOVE" };
    static int values[] = { GENERATE, ISEND, GETSELECT, ISSELECTNOW, FO2TOP, ISFO2TOP, REMOVE };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 7);
    return MsgAction_Meta;
}
}
}

