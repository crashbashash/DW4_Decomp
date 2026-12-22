namespace Gap {
namespace Bec {

igMetaObject *beTextureCtrl::_Meta;
igMetaField *beTextureCtrl::k_isFirstTime;
igMetaField *beTextureCtrl::k_work;

beTextureCtrl *beTextureCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beTextureCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beTextureCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beTextureCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTextureCtrl::retrieveVTablePointer()
{
    beTextureCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beTextureCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTextureCtrl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beTextureCtrlWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beTextureCtrl",
        sizeof(beTextureCtrl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beTextureCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isFirstTime", "_work" };
    static igMetaField **enumStorage[] = { &k_isFirstTime, &k_work };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beTextureCtrlWork::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

