namespace Gap {
namespace Opt {

igMetaObject *igItemDataBaseField::_Meta;
igItemDataBaseField *igItemDataBaseField::_MetaField;

igMetaObject *igItemDataBaseField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igItemDataBaseField::retrieveVTablePointer()
{
    igItemDataBaseField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igItemDataBaseField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igItemDataBaseField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCompoundMetaField::arkRegisterInternal,
        igCompoundMetaField::getClassMeta,
        getClassMetaSafe,
        "igItemDataBaseField",
        sizeof(igItemDataBaseField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igItemDataBaseField::arkRegisterMetaValidate()
{
    igItemDataBaseField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igItemDataBaseField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igItemDataBaseField *igItemDataBaseField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}

unsigned short igItemDataBaseField::computeSize()
{
    return 0xC;
}

void igItemDataBaseField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}

void igItemDataBaseField::arkRegisterCompoundFields(igMetaFieldList *fieldList) {
    {
        igObjectRefMetaField *field = igObjectRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_interfacedMeta");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 0;
        field->_metaObject = igMetaObject::getClassTypeLazy();
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igObjectRefMetaField *field = igObjectRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_itemList");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 4;
        field->_metaObject = igMetaObjectList::getClassTypeLazy();
        field->_construct = 1;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igObjectRefMetaField *field = igObjectRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_itemName");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 8;
        field->_metaObject = igStringRefList::getClassTypeLazy();
        field->_construct = 1;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    igMetaObject::arkRegister();
    igMetaObjectList::arkRegister();
    igStringRefList::arkRegister();
}
}
}
