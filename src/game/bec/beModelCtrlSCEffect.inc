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

beModelCtrlSCEffect *beModelCtrlSCEffect::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlSCEffect *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlSCEffect::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlSCEffect::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlSubComBase::arkRegisterInternal,
        Gap::Bec::beModelCtrlSubComBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlSCEffect",
        sizeof(beModelCtrlSCEffect),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSCEffect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_geneRamNo", "_modelName", "_seqName", "_offset", "_rotation", "_isSeqDead", "_isPositionLock" };
    static igMetaField **enumStorage[] = { &k_geneRamNo, &k_modelName, &k_seqName, &k_offset, &k_rotation, &k_isSeqDead, &k_isPositionLock };
    static int offsets[] = { 20, 24, 28, 32, 44, 56, 57 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(-1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

