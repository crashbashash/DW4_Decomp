namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlSCEffect::_Meta;
igMetaField *beModelCtrlSCEffect::k_geneRamNo;
igMetaField *beModelCtrlSCEffect::k_modelName;
igMetaField *beModelCtrlSCEffect::k_seqName;
igMetaField *beModelCtrlSCEffect::k_offset;
igMetaField *beModelCtrlSCEffect::k_rotation;
igMetaField *beModelCtrlSCEffect::k_isSeqDead;
igMetaField *beModelCtrlSCEffect::k_isPositionLock;

beModelCtrlSCEffect *beModelCtrlSCEffect::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlSCEffect *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlSCEffect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlSCEffect::retrieveVTablePointer()
{
    beModelCtrlSCEffect temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlSCEffect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlSCEffect::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlSubComBase::arkRegisterInternal,
        beModelCtrlSubComBase::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlSCEffect",
        sizeof(beModelCtrlSCEffect),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSCEffect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_geneRamNo", "_modelName", "_seqName", "_offset", "_rotation", "_isSeqDead", "_isPositionLock" };
    static igMetaField **enumStorage[] = { &k_geneRamNo, &k_modelName, &k_seqName, &k_offset, &k_rotation, &k_isSeqDead, &k_isPositionLock };
    static int offsets[] = { 20, 24, 28, 32, 44, 56, 57 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

