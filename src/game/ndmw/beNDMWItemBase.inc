namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemBase::_Meta;
igMetaField *beNDMWItemBase::k_kindNo;
igMetaField *beNDMWItemBase::k_recNo;
igMetaField *beNDMWItemBase::k_isEquip;

igMetaObject *beNDMWItemBase::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWItemBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWItemBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemBase",
        sizeof(beNDMWItemBase),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemBase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_kindNo", "_recNo", "_isEquip" };
    static igMetaField **enumStorage[] = { &k_kindNo, &k_recNo, &k_isEquip };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

