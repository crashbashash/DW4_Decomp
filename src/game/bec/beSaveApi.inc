namespace Gap {
namespace Bec {

igMetaObject *beSaveApi::_Meta;
igMetaField *beSaveApi::k_orderType;
igMetaField *beSaveApi::k_isConAllChk;
igMetaField *beSaveApi::k_connect;
igMetaField *beSaveApi::k_result;
igMetaField *beSaveApi::k_isEnd;
igMetaField *beSaveApi::k_dummyCount;
igMetaField *beSaveApi::k_st0;
igMetaField *beSaveApi::k_st1;
igMetaField *beSaveApi::k_st2;
igMetaField *beSaveApi::k_st3;
igMetaField *beSaveApi::k_imageWork;
igMetaField *beSaveApi::k_mountWork;
igMetaField *beSaveApi::k_iconWork;

igMetaObject *beSaveApi::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beSaveApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSaveApi::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beSaveMemoryObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSaveApi",
        sizeof(beSaveApi),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSaveApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_orderType", "_isConAllChk", "_connect", "_result", "_isEnd", "_dummyCount", "_st0", "_st1", "_st2", "_st3", "_imageWork", "_mountWork", "_iconWork" };
    static igMetaField **enumStorage[] = { &k_orderType, &k_isConAllChk, &k_connect, &k_result, &k_isEnd, &k_dummyCount, &k_st0, &k_st1, &k_st2, &k_st3, &k_imageWork, &k_mountWork, &k_iconWork };
    static int offsets[] = { 12, 16, 20, 24, 28, 8, 32, 36, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Bec::beSaveMemoryObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Bec::beSaveMemoryObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Bec::beSaveMemoryObj::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

