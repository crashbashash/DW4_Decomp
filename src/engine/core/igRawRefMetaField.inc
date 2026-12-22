namespace Gap {
namespace Core {

igMetaObject *igRawRefMetaField::_Meta;
igRawRefMetaField *igRawRefMetaField::_MetaField;

igRawRefMetaField *igRawRefMetaField::_instantiateFromPool(igMemoryPoolView *pool)
{
    igRawRefMetaField *field;

    if (g_objectSystem->active != 0) {
        arkRegister();
        field = (igRawRefMetaField *)igMetaObject_CreateInstance(_Meta, pool);
    } else {
        field = new (0, pool) igRawRefMetaField(true);
        field->initDefaults();
        field->userConstruct(0);
    }
    return field;
}

igObject *igRawRefMetaField::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0) igRawRefMetaField(*this);
}

igMetaObject *igRawRefMetaField::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRawRefMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRawRefMetaField::retrieveVTablePointer()
{
    igRawRefMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igRawRefMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igRawRefMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igRefMetaField::arkRegisterInternal,
        Gap::Core::igRefMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igRawRefMetaField",
        sizeof(igRawRefMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igRawRefMetaField::arkRegisterMetaValidate()
{
    igRawRefMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igRawRefMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

igRawRefMetaField *igRawRefMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

