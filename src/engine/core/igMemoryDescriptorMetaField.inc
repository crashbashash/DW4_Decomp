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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryDescriptorMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryDescriptorMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCompoundMetaField::arkRegisterInternal,
        igCompoundMetaField::getClassMeta,
        getClassMetaSafe,
        "igMemoryDescriptorMetaField",
        sizeof(igMemoryDescriptorMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igMemoryDescriptorMetaField::arkRegisterMetaValidate()
{
    igMemoryDescriptorMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igMemoryDescriptorMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
        igMetaField *field = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

