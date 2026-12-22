namespace Gap {
namespace Audio {

igMetaObject *igAudioContext::_Meta;
igMetaField *igAudioContext::k_immediateMode;

igAudioContext *igAudioContext::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAudioContext *)_Meta->createInstance(pool);
}

igMetaObject *igAudioContext::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAudioContext::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAudioContext::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAudioContext::arkRegisterInternal()
{
    AudioLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAudioContext",
        sizeof(igAudioContext),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igAudioContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_immediateMode" };
    static igMetaField **enumStorage[] = { &k_immediateMode };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2AudioContext::getClassMetaSafe;
}
}
}
