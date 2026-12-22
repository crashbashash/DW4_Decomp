namespace Gap {
namespace Bec {

igMetaObject *beNDMWTitle2Option::_Meta;
igMetaField *beNDMWTitle2Option::k_name;
igMetaField *beNDMWTitle2Option::k_messenger;
igMetaField *beNDMWTitle2Option::k_selLang;
igMetaField *beNDMWTitle2Option::k_ctrlPos;
igMetaField *beNDMWTitle2Option::k_isOK;
igMetaField *beNDMWTitle2Option::k_comConf;
igMetaField *beNDMWTitle2Option::k_lightConf;
igMetaField *beNDMWTitle2Option::k_oldCountry;
igMetaField *beNDMWTitle2Option::k_dispComConf;
igMetaField *beNDMWTitle2Option::k_dispLightConf;
igMetaField *beNDMWTitle2Option::k_dispCountryConf;

beNDMWTitle2Option *beNDMWTitle2Option::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWTitle2Option *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWTitle2Option::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWTitle2Option::retrieveVTablePointer()
{
    beNDMWTitle2Option temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWTitle2Option::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWTitle2Option::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWTitle2Option",
        sizeof(beNDMWTitle2Option),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWTitle2Option::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_selLang", "_ctrlPos", "_isOK", "_comConf", "_lightConf", "_oldCountry", "_dispComConf", "_dispLightConf", "_dispCountryConf" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_selLang, &k_ctrlPos, &k_isOK, &k_comConf, &k_lightConf, &k_oldCountry, &k_dispComConf, &k_dispLightConf, &k_dispCountryConf };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("OPTION");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

