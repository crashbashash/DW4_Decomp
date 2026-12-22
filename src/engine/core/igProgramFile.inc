namespace Gap {
namespace Core {

igMetaObject *igProgramFile::_Meta;
igMetaField *igProgramFile::k_fileName;
igMetaField *igProgramFile::k_file;

igMetaObject *igProgramFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igProgramFile::retrieveVTablePointer()
{
    igProgramFile temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igProgramFile::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igProgramFile::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igFile::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igProgramFile",
        sizeof(igProgramFile),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igProgramFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_fileName", "_file" };
    static igMetaField **enumStorage[] = { &k_fileName, &k_file };
    static int offsets[] = { 8, 12 };
    _Meta->_persistent = 0;
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igFile::getClassTypeLazy();
        metaField->_construct = 0;
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    _Meta->_abstractProxy = (int)Gap::Core::igElfFile::getClassMetaSafe;
}
}
}

