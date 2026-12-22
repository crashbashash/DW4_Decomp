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

    _libIGCore_Init();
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
        field->setFieldName("_sizeAndStatus");
        field->_offset = 0;
        field->validate();
        fieldList->append(field);
        field->release();
    }
}
}
}
