namespace Gap {
namespace Core {

igMetaObject *igMemoryDescriptorMetaField::_Meta;
igMemoryDescriptorMetaField *igMemoryDescriptorMetaField::_MetaField;

igMetaObject *igMemoryDescriptorMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryDescriptorMetaField::retrieveVTablePointer()
{
    igMemoryDescriptorMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMemoryDescriptorMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMemoryDescriptorMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igCompoundMetaField::arkRegisterInternal,
        Gap::Core::igCompoundMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMemoryDescriptorMetaField",
        sizeof(igMemoryDescriptorMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igMemoryDescriptorMetaField::arkRegisterMetaValidate()
{
    igMemoryDescriptorMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igMemoryDescriptorMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

/* Vtable slot 25 of igMemoryDescriptorMetaField: the byte size of the field's storage. The array
 * metafields return `_num * element size` from this slot (truncated to the reflected 16-bit
 * `_size`); a memory descriptor stores a single 32-bit reference, so it returns 4. The receiver is
 * not touched, hence no parameters. */
unsigned short igMemoryDescriptorMetaField::computeSize()
{
    return sizeof(unsigned int);
}

void igMemoryDescriptorMetaField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}

void igMemoryDescriptorMetaField::arkRegisterCompoundFields(igMetaFieldList *fieldList)
{
    {
        igMetaField *field = igUnsignedIntMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_sizeAndStatus");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 0;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
}
}
}

