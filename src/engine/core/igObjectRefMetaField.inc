namespace Gap {
namespace Core {

igMetaObject *igObjectRefMetaField::_Meta;
igObjectRefMetaField *igObjectRefMetaField::_MetaField;
igMetaField *igObjectRefMetaField::k_metaObject;
igMetaField *igObjectRefMetaField::k_refCounted;
igMetaField *igObjectRefMetaField::k_poolName;

/* Same factory shape for an igObjectRefMetaField (68-byte instance). */
igObjectRefMetaField *igObjectRefMetaField::_instantiateFromPool(igMemoryPoolView *pool)
{
    igObjectRefMetaField *field;

    if (g_objectSystem->active != 0) {
        arkRegister();
        field = (igObjectRefMetaField *)igMetaObject_CreateInstance(_Meta, pool);
    } else {
        field = new (0, pool) igObjectRefMetaField(true);
        field->initDefaults();
        field->userConstruct(0);
    }
    return field;
}

igObject *igObjectRefMetaField::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0) igObjectRefMetaField(*this);
}

igMetaObject *igObjectRefMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectRefMetaField::retrieveVTablePointer()
{
    igObjectRefMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igObjectRefMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igObjectRefMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igMetaObject_EnsureRegistered, arkRegisterMetaValidate, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igRefMetaField::arkRegisterInternal,
        Gap::Core::igRefMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igObjectRefMetaField",
        sizeof(igObjectRefMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igObjectRefMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_metaObject", "_refCounted", "_poolName" };
    static igMetaField **enumStorage[] = { &k_metaObject, &k_refCounted, &k_poolName };
    static int offsets[] = { 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
        metaField->_refCounted = 0;
        metaField->_deepCopyMethod = 1;
        metaField->_shallowCopyMethod = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igObjectRefMetaField::arkRegisterMetaValidate()
{
    igObjectRefMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igObjectRefMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

igObjectRefMetaField *igObjectRefMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

