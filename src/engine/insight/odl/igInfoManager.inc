namespace Gap {
namespace Insight {

igMetaObject *igInfoManager::_Meta;
igMetaField *igInfoManager::k_insight;

igMetaObject *igInfoManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igInfoManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInfoManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInsightCore::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igInfoManager",
        sizeof(igInfoManager),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igInfoManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insight" };
    static igMetaField **enumStorage[] = { &k_insight };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
