namespace Gap {
namespace Gfx {

igMetaObject *igPsx2VertexStream::_Meta;
igMetaField *igPsx2VertexStream::k_scaleAlphaState;
igMetaField *igPsx2VertexStream::k_syncSequence;
igMetaField *igPsx2VertexStream::k_textureCoordCompiled;
igMetaField *igPsx2VertexStream::k_multipassCompiled;
igMetaField *igPsx2VertexStream::k_blendMatrixCount;
igMetaField *igPsx2VertexStream::k_blendIndexCount;
igMetaField *igPsx2VertexStream::k_vertexCountCompiled;
igMetaField *igPsx2VertexStream::k_renderListHandle;
igMetaField *igPsx2VertexStream::k_dmaBuffer;
igMetaField *igPsx2VertexStream::k_dmaBufferStruct;

igMetaObject *igPsx2VertexStream::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2VertexStream::retrieveVTablePointer()
{
    igPsx2VertexStream temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2VertexStream::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2VertexStream::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVertexStream::arkRegisterInternal,
        igVertexStream::getClassMeta,
        getClassMetaSafe,
        "igPsx2VertexStream",
        sizeof(igPsx2VertexStream),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igPsx2VertexStream::arkRegisterUser,
        0
    );
}

void igPsx2VertexStream::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntArrayMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_scaleAlphaState", "_syncSequence", "_textureCoordCompiled", "_multipassCompiled", "_blendMatrixCount", "_blendIndexCount", "_vertexCountCompiled", "_renderListHandle", "_dmaBuffer", "_dmaBufferStruct" };
    static igMetaField **enumStorage[] = { &k_scaleAlphaState, &k_syncSequence, &k_textureCoordCompiled, &k_multipassCompiled, &k_blendMatrixCount, &k_blendIndexCount, &k_vertexCountCompiled, &k_renderListHandle, &k_dmaBuffer, &k_dmaBufferStruct };
    static int offsets[] = { 36, 40, 48, 112, 116, 120, 124, 128, 132, 136 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_persistent = 0;
    }
    {
        igUnsignedIntArrayMetaField *metaField = (igUnsignedIntArrayMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_num = 16;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igPsx2VertexStream::arkRegisterUser()
{
    userRegister();
}
}
}
