namespace Gap {
namespace Core {

igMetaObject *igPsx2Semaphore::_Meta;
igMetaField *igPsx2Semaphore::k_semaID;
igMetaField *igPsx2Semaphore::k_initCount;
igMetaField *igPsx2Semaphore::k_maxCount;

igMetaObject *igPsx2Semaphore::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Semaphore::retrieveVTablePointer()
{
    igPsx2Semaphore temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2Semaphore::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2Semaphore::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igSemaphore::arkRegisterInternal,
        Gap::Core::igSemaphore::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2Semaphore",
        sizeof(igPsx2Semaphore),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2Semaphore::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_semaID", "_initCount", "_maxCount" };
    static igMetaField **enumStorage[] = { &k_semaID, &k_initCount, &k_maxCount };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igSemaphore::getClassMetaSafe;
}
}
}

