namespace Gap {
namespace Sg {

igMetaObject *igLightStateSet::_Meta;
igMetaField *igLightStateSet::k_lightEnables;

igMetaObject *igLightStateSet::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightStateSet::retrieveVTablePointer()
{
    igLightStateSet temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igLightStateSet::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightStateSet::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightStateAttrList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igLightStateSet",
        sizeof(igLightStateSet),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLightStateSet::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_lightEnables" };
    static igMetaField **enumStorage[] = { &k_lightEnables };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igLightStateAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
        metaField->_shallowCopyMethod = igMetaField::kCopyByValueShallow;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
