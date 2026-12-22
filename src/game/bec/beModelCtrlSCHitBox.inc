namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlSCHitBox::_Meta;
igMetaField *beModelCtrlSCHitBox::k_kind;
igMetaField *beModelCtrlSCHitBox::k_bulletMode;
igMetaField *beModelCtrlSCHitBox::k_endFrame;
igMetaField *beModelCtrlSCHitBox::k_offset;
igMetaField *beModelCtrlSCHitBox::k_boxSize;
igMetaField *beModelCtrlSCHitBox::k_isPositionLock;

beModelCtrlSCHitBox *beModelCtrlSCHitBox::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlSCHitBox *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlSCHitBox::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlSCHitBox::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlSubComBase::arkRegisterInternal,
        beModelCtrlSubComBase::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlSCHitBox",
        sizeof(beModelCtrlSCHitBox),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSCHitBox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_kind", "_bulletMode", "_endFrame", "_offset", "_boxSize", "_isPositionLock" };
    static igMetaField **enumStorage[] = { &k_kind, &k_bulletMode, &k_endFrame, &k_offset, &k_boxSize, &k_isPositionLock };
    static int offsets[] = { 20, 24, 28, 32, 44, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

