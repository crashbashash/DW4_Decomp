namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlSCHitBox::_Meta;
igMetaField *beModelCtrlSCHitBox::k_kind;
igMetaField *beModelCtrlSCHitBox::k_bulletMode;
igMetaField *beModelCtrlSCHitBox::k_endFrame;
igMetaField *beModelCtrlSCHitBox::k_offset;
igMetaField *beModelCtrlSCHitBox::k_boxSize;
igMetaField *beModelCtrlSCHitBox::k_isPositionLock;

beModelCtrlSCHitBox *beModelCtrlSCHitBox::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlSCHitBox *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlSCHitBox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlSCHitBox::retrieveVTablePointer()
{
    beModelCtrlSCHitBox temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlSCHitBox::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlSCHitBox::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlSubComBase::arkRegisterInternal,
        Gap::Bec::beModelCtrlSubComBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlSCHitBox",
        sizeof(beModelCtrlSCHitBox),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSCHitBox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_kind", "_bulletMode", "_endFrame", "_offset", "_boxSize", "_isPositionLock" };
    static igMetaField **enumStorage[] = { &k_kind, &k_bulletMode, &k_endFrame, &k_offset, &k_boxSize, &k_isPositionLock };
    static int offsets[] = { 20, 24, 28, 32, 44, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

