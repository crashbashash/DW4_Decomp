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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2AudioContext::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2AudioContext::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igPsx2IopRpcConnection::arkRegister, Gap::Core::igThread::arkRegister, Gap::Display::igWindow::arkRegister, 0 };

    AudioLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Audio::igAudioContext::arkRegisterInternal,
        Gap::Audio::igAudioContext::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2AudioContext",
        sizeof(igPsx2AudioContext),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2AudioContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_connection", "_streamingThread", "_window", "_sdInitValue", "_callBackForSetSourceDataASync", "_maxWavCount", "_maxVagCount", "_batchMemory", "_batchOffset", "_lastRequestID" };
    static igMetaField **enumStorage[] = { &k_connection, &k_streamingThread, &k_window, &k_sdInitValue, &k_callBackForSetSourceDataASync, &k_maxWavCount, &k_maxVagCount, &k_batchMemory, &k_batchOffset, &k_lastRequestID };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igPsx2IopRpcConnection::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igThread::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Display::igWindow::getClassTypeLazy();
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(2);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(48);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_memType = (int)Gap::Core::igUnsignedIntMetaField::getMetaField();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Display::igWindow::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Audio::igAudioContext::getClassMetaSafe;
}
}
}
