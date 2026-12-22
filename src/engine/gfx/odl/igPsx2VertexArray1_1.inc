namespace Gap {
namespace Gfx {

igMetaObject *igPsx2VertexArray1_1::_Meta;
igMetaField *igPsx2VertexArray1_1::k_pBlendedVertsList;
igMetaField *igPsx2VertexArray1_1::k_pBlendedNormsList;
igMetaField *igPsx2VertexArray1_1::k_pWaitSeqList;
igMetaField *igPsx2VertexArray1_1::k_lastArrayUsed;
igMetaField *igPsx2VertexArray1_1::k_lSequence;
igMetaField *igPsx2VertexArray1_1::k_textureCoordCompiled;
igMetaField *igPsx2VertexArray1_1::k_multipassCompiled;

igMetaObject *igPsx2VertexArray1_1::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPsx2VertexArray1_1::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2VertexArray1_1::retrieveVTablePointer()
{
    igPsx2VertexArray1_1 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2VertexArray1_1::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2VertexArray1_1::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPointerList::arkRegister, igPsx2LongList::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVertexArray1_1::arkRegisterInternal,
        igVertexArray1_1::getClassMeta,
        getClassMetaSafe,
        "igPsx2VertexArray1_1",
        sizeof(igPsx2VertexArray1_1),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2VertexArray1_1::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_pBlendedVertsList", "_pBlendedNormsList", "_pWaitSeqList", "_lastArrayUsed", "_lSequence", "_textureCoordCompiled", "_multipassCompiled" };
    static igMetaField **enumStorage[] = { &k_pBlendedVertsList, &k_pBlendedNormsList, &k_pWaitSeqList, &k_lastArrayUsed, &k_lSequence, &k_textureCoordCompiled, &k_multipassCompiled };
    static int offsets[] = { 48, 52, 56, 60, 64, 72, 136 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPointerList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igPointerList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igPsx2LongList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_persistent = 0;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_num = 16;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igVertexArray1_1::getClassMetaSafe;
}
}
}
