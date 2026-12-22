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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCharMetricsMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCharMetricsMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCompoundMetaField::arkRegisterInternal,
        igCompoundMetaField::getClassMeta,
        getClassMetaSafe,
        "igCharMetricsMetaField",
        sizeof(igCharMetricsMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igCharMetricsMetaField::arkRegisterMetaValidate()
{
    igCharMetricsMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igCharMetricsMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField = _MetaField;
        if (metaField != 0) {
            getMetaFieldTypes()->append(metaField);
            {
                igObject *held = _MetaField;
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
        igMetaField *field = igUnsignedShortMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
        igMetaField *field = igFloatMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
        igMetaField *field = igVec2fMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
        igMetaField *field = igVec2fMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
        igMetaField *field = igVec2fMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
        igMetaField *field = igVec2fMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
