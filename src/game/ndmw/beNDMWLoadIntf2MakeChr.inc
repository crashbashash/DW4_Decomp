namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2MakeChr::_Meta;
igMetaField *beNDMWLoadIntf2MakeChr::k_name;
igMetaField *beNDMWLoadIntf2MakeChr::k_chaSelDegi;
igMetaField *beNDMWLoadIntf2MakeChr::k_degiName;
igMetaField *beNDMWLoadIntf2MakeChr::k_nameCur;
igMetaField *beNDMWLoadIntf2MakeChr::k_mojiSelPoint;

beNDMWLoadIntf2MakeChr *beNDMWLoadIntf2MakeChr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2MakeChr *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2MakeChr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2MakeChr::retrieveVTablePointer()
{
    beNDMWLoadIntf2MakeChr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2MakeChr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2MakeChr::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2MakeChr",
        sizeof(beNDMWLoadIntf2MakeChr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLoadIntf2MakeChr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igCharArrayMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_chaSelDegi", "_degiName", "_nameCur", "_mojiSelPoint" };
    static igMetaField **enumStorage[] = { &k_chaSelDegi, &k_degiName, &k_nameCur, &k_mojiSelPoint };
    static int offsets[] = { 48, 16, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("MAKECHR");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igCharArrayMetaField *metaField = (igCharArrayMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_num = 32;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

