namespace Gap {
namespace Bec {

igMetaObject *beNDMWAfsStageLoad::_Meta;
igMetaField *beNDMWAfsStageLoad::k_insight;
igMetaField *beNDMWAfsStageLoad::k_stage;

igMetaObject *beNDMWAfsStageLoad::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWAfsStageLoad::retrieveVTablePointer()
{
    beNDMWAfsStageLoad temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWAfsStageLoad::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWAfsStageLoad::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInsightCore::arkRegister, igNamedObject::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAction::arkRegisterInternal,
        igAction::getClassMeta,
        getClassMetaSafe,
        "beNDMWAfsStageLoad",
        sizeof(beNDMWAfsStageLoad),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWAfsStageLoad::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insight", "_stage" };
    static igMetaField **enumStorage[] = { &k_insight, &k_stage };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNamedObject::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

