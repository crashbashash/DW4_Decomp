namespace Gap {
namespace Bec {

igMetaObject *beSound::_Meta;
igMetaField *beSound::k_cri;
igMetaField *beSound::k_currentBGM;
igMetaField *beSound::k_playSEs;

beSound *beSound::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSound *)_Meta->createInstance(pool);
}

igMetaObject *beSound::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSound::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSound::retrieveVTablePointer()
{
    beSound temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSound::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSound::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beCri::arkRegister, bePlaySEList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beSound",
        sizeof(beSound),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSound::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_cri", "_currentBGM", "_playSEs" };
    static igMetaField **enumStorage[] = { &k_cri, &k_currentBGM, &k_playSEs };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beCri::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = bePlaySEList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

