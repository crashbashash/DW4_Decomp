namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlHITBOX::_Meta;
igMetaField *beModelCtrlHITBOX::k_kind;
igMetaField *beModelCtrlHITBOX::k_start;
igMetaField *beModelCtrlHITBOX::k_length;
igMetaField *beModelCtrlHITBOX::k_offset;
igMetaField *beModelCtrlHITBOX::k_boxSize;

beModelCtrlHITBOX *beModelCtrlHITBOX::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlHITBOX *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlHITBOX::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlHITBOX::retrieveVTablePointer()
{
    beModelCtrlHITBOX temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlHITBOX::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlHITBOX::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlHITBOX",
        sizeof(beModelCtrlHITBOX),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlHITBOX::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_kind", "_start", "_length", "_offset", "_boxSize" };
    static igMetaField **enumStorage[] = { &k_kind, &k_start, &k_length, &k_offset, &k_boxSize };
    static int offsets[] = { 12, 16, 20, 24, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

