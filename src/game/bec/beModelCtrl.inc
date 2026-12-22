namespace Gap {
namespace Bec {

igMetaObject *beModelCtrl::_Meta;
igMetaField *beModelCtrl::k_luaManager;
igMetaField *beModelCtrl::k_targetObj;
igMetaField *beModelCtrl::k_isDebugHitBox;

igMetaObject *beModelCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beModelCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLua::arkRegister, beTargetObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beModelCtrl",
        sizeof(beModelCtrl),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_luaManager", "_targetObj", "_isDebugHitBox" };
    static igMetaField **enumStorage[] = { &k_luaManager, &k_targetObj, &k_isDebugHitBox };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beLua::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beTargetObj::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

