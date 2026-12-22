namespace Gap {
namespace Bec {

igMetaObject *beParticleCtrl2InfoWork::_Meta;
igMetaField *beParticleCtrl2InfoWork::k_positionLockNode;
igMetaField *beParticleCtrl2InfoWork::k_positionLockOffset;

beParticleCtrl2InfoWork *beParticleCtrl2InfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beParticleCtrl2InfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beParticleCtrl2InfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beParticleCtrl2InfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beParticleCtrl2InfoWork::retrieveVTablePointer()
{
    beParticleCtrl2InfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beParticleCtrl2InfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beParticleCtrl2InfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlNode2::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beParticleCtrl2InfoWork",
        sizeof(beParticleCtrl2InfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beParticleCtrl2InfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_positionLockNode", "_positionLockOffset" };
    static igMetaField **enumStorage[] = { &k_positionLockNode, &k_positionLockOffset };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beModelCtrlNode2::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

