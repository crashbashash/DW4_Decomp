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

beNDMWTitle2Option *beNDMWTitle2Option::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWTitle2Option *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWTitle2Option::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWTitle2Option::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessenger::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWTitle2Option",
        sizeof(beNDMWTitle2Option),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWTitle2Option::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_selLang", "_ctrlPos", "_isOK", "_comConf", "_lightConf", "_oldCountry", "_dispComConf", "_dispLightConf", "_dispCountryConf" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_selLang, &k_ctrlPos, &k_isOK, &k_comConf, &k_lightConf, &k_oldCountry, &k_dispComConf, &k_dispLightConf, &k_dispCountryConf };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("OPTION");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

