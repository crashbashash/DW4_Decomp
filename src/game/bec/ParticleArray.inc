namespace Gap {
namespace Bec {

igMetaObject *ParticleArray::_Meta;
igMetaField *ParticleArray::k_xImageCount;
igMetaField *ParticleArray::k_yImageCount;
igMetaField *ParticleArray::k_loopTime;
igMetaField *ParticleArray::k_continuousTime;
igMetaField *ParticleArray::k_startOffset;
igMetaField *ParticleArray::k_hasTextureCoordinates;
igMetaField *ParticleArray::k_vertexArray1;
igMetaField *ParticleArray::k_vertexArray2;
igMetaField *ParticleArray::k_whichVertexArray;
igMetaField *ParticleArray::k_setConstant1;
igMetaField *ParticleArray::k_setConstant2;

igMetaObject *ParticleArray::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *ParticleArray::retrieveVTablePointer()
{
    ParticleArray temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void ParticleArray::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *ParticleArray::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexArray::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igParticleArray::arkRegisterInternal,
        igParticleArray::getClassMeta,
        getClassMetaSafe,
        "ParticleArray",
        sizeof(ParticleArray),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void ParticleArray::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_xImageCount", "_yImageCount", "_loopTime", "_continuousTime", "_startOffset", "_hasTextureCoordinates", "_vertexArray1", "_vertexArray2", "_whichVertexArray", "_setConstant1", "_setConstant2" };
    static igMetaField **enumStorage[] = { &k_xImageCount, &k_yImageCount, &k_loopTime, &k_continuousTime, &k_startOffset, &k_hasTextureCoordinates, &k_vertexArray1, &k_vertexArray2, &k_whichVertexArray, &k_setConstant1, &k_setConstant2 };
    static int offsets[] = { 92, 96, 100, 101, 104, 108, 112, 116, 120, 121, 122 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1.0f);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igVertexArray::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igVertexArray::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

