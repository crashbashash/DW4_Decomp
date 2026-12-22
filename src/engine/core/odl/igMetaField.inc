static const char *g_igMetaField_resetTypeNames[] = {
    "kResetByValue", "kResetByValueShallow", "kResetByReference", "kResetByNoReset",
};
static int g_igMetaField_resetTypeValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Core {

igMetaEnum *igMetaField::ResetType_Meta;

igMetaEnum *igMetaField::getResetTypeMetaEnum() {
    if (ResetType_Meta == 0) {
        ResetType_Meta = igMetaEnum::createMetaEnum("ResetType", g_igMetaField_resetTypeNames, g_igMetaField_resetTypeValues, 4);
    }
    return ResetType_Meta;
}

igMetaObject *igMetaField::_Meta;
igMetaField *igMetaField::k_offset;
igMetaField *igMetaField::k_fieldName;
igMetaField *igMetaField::k_typeIndex;
igMetaField *igMetaField::k_internalIndex;
igMetaField *igMetaField::k_size;
igMetaField *igMetaField::k_parentMetaObject;
igMetaField *igMetaField::k_externalEnumStorage;
igMetaField *igMetaField::k_default;
igMetaField *igMetaField::k_resetMethod;
igMetaField *igMetaField::k_isRunTime;
igMetaField *igMetaField::k_persistent;
igMetaField *igMetaField::k_shallowCopyMethod;
igMetaField *igMetaField::k_deepCopyMethod;
igMetaField *igMetaField::k_constructCopyMethod;
igMetaField *igMetaField::k_isAlikeExactlyMethod;
igMetaField *igMetaField::k_isAlikeDeepMethod;
igMetaField *igMetaField::k_isAlikeShallowMethod;
igMetaField *igMetaField::k_invarianceFunction;

igMetaObject *igMetaField::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMetaField::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, 0 };

    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMetaField",
        sizeof(igMetaField),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_offset", "_fieldName", "_typeIndex", "_internalIndex", "_size", "_parentMetaObject", "_externalEnumStorage", "_default", "_resetMethod", "_isRunTime", "_persistent", "_shallowCopyMethod", "_deepCopyMethod", "_constructCopyMethod", "_isAlikeExactlyMethod", "_isAlikeDeepMethod", "_isAlikeShallowMethod", "_invarianceFunction" };
    static igMetaField **enumStorage[] = { &k_offset, &k_fieldName, &k_typeIndex, &k_internalIndex, &k_size, &k_parentMetaObject, &k_externalEnumStorage, &k_default, &k_resetMethod, &k_isRunTime, &k_persistent, &k_shallowCopyMethod, &k_deepCopyMethod, &k_constructCopyMethod, &k_isAlikeExactlyMethod, &k_isAlikeDeepMethod, &k_isAlikeShallowMethod, &k_invarianceFunction };
    static int offsets[] = { 8, 12, 16, 18, 20, 24, 28, 32, 36, 37, 38, 39, 40, 41, 42, 43, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 18);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
        metaField->_persistent = 0;
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(0);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(1);
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(1);
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(0);
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault(0);
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(0);
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(1);
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->setDefault(2);
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
