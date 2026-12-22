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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { beLua_EnsureRegistered, Gap::Bec::beTargetObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_luaManager", "_targetObj", "_isDebugHitBox" };
    static igMetaField **enumStorage[] = { &k_luaManager, &k_targetObj, &k_isDebugHitBox };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)beLua_GetOrCreateMetaObject();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beTargetObj::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

