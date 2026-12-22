namespace Gap {
namespace Sg {

igMetaObject *igEnbayaAnimationState::_Meta;
igMetaField *igEnbayaAnimationState::k_context;
igMetaField *igEnbayaAnimationState::k_fastCacheDecodingState;

igMetaObject *igEnbayaAnimationState::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnbayaAnimationState::retrieveVTablePointer()
{
    igEnbayaAnimationState temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnbayaAnimationState::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnbayaAnimationState::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAnimationState::arkRegisterInternal,
        igAnimationState::getClassMeta,
        getClassMetaSafe,
        "igEnbayaAnimationState",
        sizeof(igEnbayaAnimationState),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igEnbayaAnimationState::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_fastCacheDecodingState" };
    static igMetaField **enumStorage[] = { &k_context, &k_fastCacheDecodingState };
    static int offsets[] = { 160, 164 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igEnbayaAnimationState::arkRegisterUser()
{
    userRegister();
}

void igEnbayaAnimationState::_classDestructor()
{
    userUnregister();
}
}
}
