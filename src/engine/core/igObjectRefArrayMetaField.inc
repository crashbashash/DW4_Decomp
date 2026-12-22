namespace Gap {
namespace Core {

igMetaObject *igObjectRefArrayMetaField::_Meta;
igObjectRefArrayMetaField *igObjectRefArrayMetaField::_MetaField;
igMetaField *igObjectRefArrayMetaField::k_num;

igObjectRefArrayMetaField *igObjectRefArrayMetaField::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igObjectRefArrayMetaField *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igObjectRefArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectRefArrayMetaField::retrieveVTablePointer()
{
    igObjectRefArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igObjectRefArrayMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igObjectRefArrayMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectRefMetaField::arkRegisterInternal,
        Gap::Core::igObjectRefMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igObjectRefArrayMetaField",
        sizeof(igObjectRefArrayMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igObjectRefArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igObjectRefArrayMetaField::arkRegisterMetaValidate()
{
    igObjectRefArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igObjectRefArrayMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        metaField = _MetaField;
        if (metaField != 0) {
            getMetaFieldTypes()->append(metaField);
            {
                ::igObject *held = (::igObject *)_MetaField;
                held->release();
            }
            _MetaField->_internalIndex = (short)(getMetaFieldTypes()->_count - 1);
            _MetaField->validate();
        }
    }
}
}
}

