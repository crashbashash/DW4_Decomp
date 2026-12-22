namespace Gap {
namespace Gui {

igMetaObject *igCharMetricsMetaField::_Meta;
igCharMetricsMetaField *igCharMetricsMetaField::_MetaField;

igMetaObject *igCharMetricsMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharMetricsMetaField::retrieveVTablePointer()
{
    igCharMetricsMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCharMetricsMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCharMetricsMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igCompoundMetaField::arkRegisterInternal,
        Gap::Core::igCompoundMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCharMetricsMetaField",
        sizeof(igCharMetricsMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igCharMetricsMetaField::arkRegisterMetaValidate()
{
    igCharMetricsMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igCharMetricsMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

igCharMetricsMetaField *igCharMetricsMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}

unsigned short igCharMetricsMetaField::computeSize()
{
    return sizeof(igCharMetrics);
}

void igCharMetricsMetaField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}

void igCharMetricsMetaField::arkRegisterCompoundFields(igMetaFieldList *fieldList)
{
    {
        igMetaField *field = (igMetaField *)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("charNumber");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 0;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Core::igFloatMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("step");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 4;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Math::igVec2fMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("offset");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 8;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Math::igVec2fMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("size");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 16;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Math::igVec2fMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("texCoordMin");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 24;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Math::igVec2fMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("texCoordMax");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 32;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
}
}
}
