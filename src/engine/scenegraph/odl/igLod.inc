namespace Gap {
namespace Sg {

igMetaObject *igLod::_Meta;
igMetaField *igLod::k_rangeList;
igMetaField *igLod::k_lastRange;
igMetaField *igLod::k_lastIndex;
igMetaField *igLod::k_lastLower;
igMetaField *igLod::k_lastUpper;
igMetaField *igLod::k_center;
igMetaField *igLod::k_hysteresisList;

igMetaObject *igLod::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLod::retrieveVTablePointer()
{
    igLod temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igLod::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLod::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFloatList::arkRegister, igNode::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igLod",
        sizeof(igLod),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLod::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_rangeList", "_lastRange", "_lastIndex", "_lastLower", "_lastUpper", "_center", "_hysteresisList" };
    static igMetaField **enumStorage[] = { &k_rangeList, &k_lastRange, &k_lastIndex, &k_lastLower, &k_lastUpper, &k_center, &k_hysteresisList };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
        metaField->_shallowCopyMethod = igMetaField::kCopyByValueShallow;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNode::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0.0f);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0.0f);
        metaField->_persistent = 0;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
