namespace Gap {
namespace Core {

igMetaObject *igUnsignedIntMetaField::_Meta;
igUnsignedIntMetaField *igUnsignedIntMetaField::_MetaField;

igUnsignedIntMetaField *igUnsignedIntMetaField::_instantiateFromPool(igMemoryPoolView *pool)
{
    igUnsignedIntMetaField *field;

    if (g_objectSystem->active != 0) {
        arkRegister();
        field = (igUnsignedIntMetaField *)igMetaObject_CreateInstance(_Meta, pool);
    } else {
        field = new (0, pool) igUnsignedIntMetaField(true);
        field->initDefaults();
        field->userConstruct(0);
    }
    return field;
}

igObject *igUnsignedIntMetaField::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0) igUnsignedIntMetaField(*this);
}

igMetaObject *igUnsignedIntMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedIntMetaField::retrieveVTablePointer()
{
    igUnsignedIntMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igUnsignedIntMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igUnsignedIntMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMetaField::arkRegisterInternal,
        Gap::Core::igMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igUnsignedIntMetaField",
        sizeof(igUnsignedIntMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}


void igUnsignedIntMetaField::arkRegisterMetaValidate()
{
    igUnsignedIntMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedIntMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

igUnsignedIntMetaField *igUnsignedIntMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

