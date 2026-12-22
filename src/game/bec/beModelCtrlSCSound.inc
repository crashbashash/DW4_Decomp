namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlSCSound::_Meta;
igMetaField *beModelCtrlSCSound::k_sndName;
igMetaField *beModelCtrlSCSound::k_sndHandle;

beModelCtrlSCSound *beModelCtrlSCSound::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlSCSound *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlSCSound::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlSCSound::retrieveVTablePointer()
{
    beModelCtrlSCSound temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlSCSound::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlSCSound::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlSubComBase::arkRegisterInternal,
        beModelCtrlSubComBase::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlSCSound",
        sizeof(beModelCtrlSCSound),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSCSound::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_sndName", "_sndHandle" };
    static igMetaField **enumStorage[] = { &k_sndName, &k_sndHandle };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

