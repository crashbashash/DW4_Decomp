static const char *g_sectionOverrideModeNames[] = {
    "USE_DEFAULT_SECTION", "IGNORE_SETTING",
};
static int g_sectionOverrideModeValues[] = {
    0, 1,
};

namespace Gap {
namespace Core {

igMetaEnum *igDriverDatabase::getSECTION_OVERRIDE_MODEMetaEnum()
{
    static const char *names[] = { "USE_DEFAULT_SECTION", "IGNORE_SETTING" };
    static int values[] = { USE_DEFAULT_SECTION, IGNORE_SETTING };
    if (SECTION_OVERRIDE_MODE_Meta == 0) {
        SECTION_OVERRIDE_MODE_Meta = igMetaEnum::createMetaEnum("SECTION_OVERRIDE_MODE", names, values, 2);
    }
    return SECTION_OVERRIDE_MODE_Meta;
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

igDriverDatabase *igDriverDatabase::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igDriverDatabase *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igDriverDatabase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDriverDatabase::retrieveVTablePointer()
{
    igDriverDatabase temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igDriverDatabase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDriverDatabase::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igStringObjList::arkRegister, Gap::Core::igStringRefListList::arkRegister, Gap::Core::igRegistry::arkRegister, Gap::Core::igFile::arkRegister, Gap::Core::igStringObj::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDriverDatabase",
        sizeof(igDriverDatabase),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDriverDatabase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_currentProperties", "_subPropertyNames", "_subPropertyValues", "_overrideSource", "_overrideSourceSection", "_overrideMode", "_databaseFile", "_databaseFileName", "_rawDatabase", "_currentLine", "_verbose", "_dbIndex" };
    static igMetaField **enumStorage[] = { &k_currentProperties, &k_subPropertyNames, &k_subPropertyValues, &k_overrideSource, &k_overrideSourceSection, &k_overrideMode, &k_databaseFile, &k_databaseFileName, &k_rawDatabase, &k_currentLine, &k_verbose, &k_dbIndex };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igStringObjList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igStringRefListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igStringRefListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igRegistry::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igDriverDatabase::getSECTION_OVERRIDE_MODEMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Core::igFile::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = 3;
        metaField->_shallowCopyMethod = 3;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Core::igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = 3;
        metaField->_shallowCopyMethod = 3;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Core::igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = 3;
        metaField->_shallowCopyMethod = 3;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = 3;
        metaField->_shallowCopyMethod = 3;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = 3;
        metaField->_shallowCopyMethod = 3;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

