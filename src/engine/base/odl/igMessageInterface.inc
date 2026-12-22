namespace Gap {
namespace Opt {

igMetaObject *igMessageInterface::_Meta;
igMetaField *igMessageInterface::k_messages;

igMetaObject *igMessageInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessageInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageInterface::retrieveVTablePointer()
{
    igMessageInterface temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMessageInterface::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMessageInterface::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Opt::igMessageList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igInterface::arkRegisterInternal,
        Gap::Opt::igInterface::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMessageInterface",
        sizeof(igMessageInterface),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMessageInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_messages" };
    static igMetaField **enumStorage[] = { &k_messages };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Opt::igMessageList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
