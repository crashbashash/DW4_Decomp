namespace Gap {
namespace Bec {

igMetaObject *beSoundInfo::_Meta;
igMetaField *beSoundInfo::k_fnameList;
igMetaField *beSoundInfo::k_dataType;
igMetaField *beSoundInfo::k_baseVolume;
igMetaField *beSoundInfo::k_sndfVolume;

igMetaObject *beSoundInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSoundInfo::retrieveVTablePointer()
{
    beSoundInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSoundInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSoundInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beSoundInfo",
        sizeof(beSoundInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSoundInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_fnameList", "_dataType", "_baseVolume", "_sndfVolume" };
    static igMetaField **enumStorage[] = { &k_fnameList, &k_dataType, &k_baseVolume, &k_sndfVolume };
    static int offsets[] = { 28, 32, 36, 38 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

