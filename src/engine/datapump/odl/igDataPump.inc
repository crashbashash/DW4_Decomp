namespace Gap {
namespace Utils {

igMetaObject *igDataPump::_Meta;
igMetaField *igDataPump::k_destObj;
igMetaField *igDataPump::k_destMeta;
igMetaField *igDataPump::k_destMetaClassName;
igMetaField *igDataPump::k_destMetaFieldName;
igMetaField *igDataPump::k_dpi;

igDataPump *igDataPump::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igDataPump *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igDataPump::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataPump::retrieveVTablePointer()
{
    igDataPump temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igDataPump::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDataPump::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igObject::arkRegister, Gap::Core::igMetaField::arkRegister, Gap::Utils::igDataPumpInterface::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDataPump",
        sizeof(igDataPump),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDataPump::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_destObj", "_destMeta", "_destMetaClassName", "_destMetaFieldName", "_dpi" };
    static igMetaField **enumStorage[] = { &k_destObj, &k_destMeta, &k_destMetaClassName, &k_destMetaFieldName, &k_dpi };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igObject::getClassMeta();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igMetaField::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Utils::igDataPumpInterface::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
