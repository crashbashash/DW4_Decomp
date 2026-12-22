namespace Gap {
namespace Core {

igMetaObject *igCharMetaField::_Meta;
igCharMetaField *igCharMetaField::_MetaField;

igCharMetaField *igCharMetaField::_instantiateFromPool(igMemoryPoolView *pool)
{
    igCharMetaField *field;

    if (g_objectSystem->active != 0) {
        arkRegister();
        field = (igCharMetaField *)igMetaObject_CreateInstance(_Meta, pool);
    } else {
        field = new (0, pool) igCharMetaField(true);
        field->initDefaults();
        field->userConstruct(0);
    }
    return field;
}

igObject *igCharMetaField::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0) igCharMetaField(*this);
}

igMetaObject *igCharMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharMetaField::retrieveVTablePointer()
{
    igCharMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCharMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCharMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMetaField::arkRegisterInternal,
        Gap::Core::igMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCharMetaField",
        sizeof(igCharMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}


void igCharMetaField::arkRegisterMetaValidate()
{
    igCharMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igCharMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

igCharMetaField *igCharMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

