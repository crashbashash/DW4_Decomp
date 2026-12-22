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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igEnbayaAnimationState::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igEnbayaAnimationState::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igAnimationState::arkRegisterInternal,
        Gap::Sg::igAnimationState::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igEnbayaAnimationState",
        sizeof(igEnbayaAnimationState),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igEnbayaAnimationState::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_fastCacheDecodingState" };
    static igMetaField **enumStorage[] = { &k_context, &k_fastCacheDecodingState };
    static int offsets[] = { 160, 164 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    igMetaObject_AddExitCallback((int)_classDestructor);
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
