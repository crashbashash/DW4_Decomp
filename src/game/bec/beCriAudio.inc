namespace Gap {
namespace Bec {

igMetaObject *beCriAudio::_Meta;
igMetaField *beCriAudio::k_adxt;
igMetaField *beCriAudio::k_sndf;
igMetaField *beCriAudio::k_audioType;
igMetaField *beCriAudio::k_errVolume;

igMetaObject *beCriAudio::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCriAudio::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriAudio::retrieveVTablePointer()
{
    beCriAudio temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriAudio::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriAudio::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { Gap::igAdxAudio::arkRegister, beCriSndf::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beCriAudio",
        sizeof(beCriAudio),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCriAudio::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_adxt", "_sndf", "_audioType", "_errVolume" };
    static igMetaField **enumStorage[] = { &k_adxt, &k_sndf, &k_audioType, &k_errVolume };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = Gap::igAdxAudio::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beCriSndf::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

