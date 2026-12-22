namespace Gap {
namespace Core {

igMetaEnum *igDriverDatabase::SECTION_OVERRIDE_MODE_Meta;

igMetaEnum *igDriverDatabase::getSECTION_OVERRIDE_MODEMetaEnum()
{
    static const char *names[] = { "USE_DEFAULT_SECTION", "IGNORE_SETTING" };
    static int values[] = { USE_DEFAULT_SECTION, IGNORE_SETTING };
    if (SECTION_OVERRIDE_MODE_Meta == 0) {
        SECTION_OVERRIDE_MODE_Meta = igMetaEnum::createMetaEnum("SECTION_OVERRIDE_MODE", names, values, 2);
    }
    return SECTION_OVERRIDE_MODE_Meta;
}

/* The original's linker left this one out, for nothing calls it. Its texts are in the game in this place, because
 * _propertyTypeNames shares them. */
igMetaEnum *igDriverDatabase::getDRIVER_PROPERTY_TYPEMetaEnum()
{
    static const char *names[] = { "OS", "PLATFORM", "PLATFORM_VERSION", "VENDOR", "CHIPSET", "DRIVER", "CPU_VENDOR", "CPU_TYPE", "GFX_CAPABILITY", "USER_STRING", "USER_INT", "USER_FLOAT", "USER_BOOL", "NUM_PROPERTY_TYPES" };
    static int values[] = { OS, PLATFORM, PLATFORM_VERSION, VENDOR, CHIPSET, DRIVER, CPU_VENDOR, CPU_TYPE, GFX_CAPABILITY, USER_STRING, USER_INT, USER_FLOAT, USER_BOOL, NUM_PROPERTY_TYPES };
    if (DRIVER_PROPERTY_TYPE_Meta == 0) {
        DRIVER_PROPERTY_TYPE_Meta = igMetaEnum::createMetaEnum("DRIVER_PROPERTY_TYPE", names, values, 14);
    }
    return DRIVER_PROPERTY_TYPE_Meta;
}

igMetaObject *igDriverDatabase::_Meta;
igMetaField *igDriverDatabase::k_currentProperties;
igMetaField *igDriverDatabase::k_subPropertyNames;
igMetaField *igDriverDatabase::k_subPropertyValues;
igMetaField *igDriverDatabase::k_overrideSource;
igMetaField *igDriverDatabase::k_overrideSourceSection;
igMetaField *igDriverDatabase::k_overrideMode;
igMetaField *igDriverDatabase::k_databaseFile;
igMetaField *igDriverDatabase::k_databaseFileName;
igMetaField *igDriverDatabase::k_rawDatabase;
igMetaField *igDriverDatabase::k_currentLine;
igMetaField *igDriverDatabase::k_verbose;
igMetaField *igDriverDatabase::k_dbIndex;

igDriverDatabase *igDriverDatabase::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDriverDatabase *)_Meta->createInstance(pool);
}

igMetaObject *igDriverDatabase::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDriverDatabase::retrieveVTablePointer()
{
    igDriverDatabase temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igDriverDatabase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDriverDatabase::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringObjList::arkRegister, igStringRefListList::arkRegister, igRegistry::arkRegister, igFile::arkRegister, igStringObj::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDriverDatabase",
        sizeof(igDriverDatabase),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDriverDatabase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_currentProperties", "_subPropertyNames", "_subPropertyValues", "_overrideSource", "_overrideSourceSection", "_overrideMode", "_databaseFile", "_databaseFileName", "_rawDatabase", "_currentLine", "_verbose", "_dbIndex" };
    static igMetaField **enumStorage[] = { &k_currentProperties, &k_subPropertyNames, &k_subPropertyValues, &k_overrideSource, &k_overrideSourceSection, &k_overrideMode, &k_databaseFile, &k_databaseFileName, &k_rawDatabase, &k_currentLine, &k_verbose, &k_dbIndex };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igStringObjList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igStringRefListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igStringRefListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igRegistry::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igDriverDatabase::getSECTION_OVERRIDE_MODEMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igFile::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReset;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReset;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReset;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReset;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReset;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReset;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReset;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReset;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
