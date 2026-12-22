namespace Gap {
namespace Audio {

igMetaObject *igPsx2AudioContext::_Meta;
igMetaField *igPsx2AudioContext::k_connection;
igMetaField *igPsx2AudioContext::k_streamingThread;
igMetaField *igPsx2AudioContext::k_window;
igMetaField *igPsx2AudioContext::k_sdInitValue;
igMetaField *igPsx2AudioContext::k_callBackForSetSourceDataASync;
igMetaField *igPsx2AudioContext::k_maxWavCount;
igMetaField *igPsx2AudioContext::k_maxVagCount;
igMetaField *igPsx2AudioContext::k_batchMemory;
igMetaField *igPsx2AudioContext::k_batchOffset;
igMetaField *igPsx2AudioContext::k_lastRequestID;

igMetaObject *igPsx2AudioContext::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2AudioContext::retrieveVTablePointer()
{
    igPsx2AudioContext temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2AudioContext::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2AudioContext::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2IopRpcConnection::arkRegister, igThread::arkRegister, igWindow::arkRegister, 0 };

    AudioLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAudioContext::arkRegisterInternal,
        igAudioContext::getClassMeta,
        getClassMetaSafe,
        "igPsx2AudioContext",
        sizeof(igPsx2AudioContext),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2AudioContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_connection", "_streamingThread", "_window", "_sdInitValue", "_callBackForSetSourceDataASync", "_maxWavCount", "_maxVagCount", "_batchMemory", "_batchOffset", "_lastRequestID" };
    static igMetaField **enumStorage[] = { &k_connection, &k_streamingThread, &k_window, &k_sdInitValue, &k_callBackForSetSourceDataASync, &k_maxWavCount, &k_maxVagCount, &k_batchMemory, &k_batchOffset, &k_lastRequestID };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2IopRpcConnection::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igThread::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igWindow::getClassTypeLazy();
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(2);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(48);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_memType = igUnsignedIntMetaField::getMetaField();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igWindow::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igAudioContext::getClassMetaSafe;
}
}
}
