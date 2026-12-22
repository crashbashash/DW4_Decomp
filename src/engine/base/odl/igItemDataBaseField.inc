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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igItemDataBaseField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igItemDataBaseField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igCompoundMetaField::arkRegisterInternal,
        Gap::Core::igCompoundMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igItemDataBaseField",
        sizeof(igItemDataBaseField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igItemDataBaseField::arkRegisterMetaValidate()
{
    igItemDataBaseField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igItemDataBaseField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
        igObjectRefMetaField *field = (igObjectRefMetaField *)Gap::Core::igObjectRefMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_interfacedMeta");
            ((Gap::Core::igMetaField *)field)->setFieldName((void **)&name.p);
        }
        ((Gap::Core::igMetaField *)field)->_offset = 0;
        field->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
        ((Gap::Core::igMetaField *)field)->validate();
        ((Gap::Core::igObjectList *)fieldList)->append((Gap::Core::igObject *)field);
        ((::igObject *)field)->release();
    }
    {
        igObjectRefMetaField *field = (igObjectRefMetaField *)Gap::Core::igObjectRefMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_itemList");
            ((Gap::Core::igMetaField *)field)->setFieldName((void **)&name.p);
        }
        ((Gap::Core::igMetaField *)field)->_offset = 4;
        field->_metaObject = (int)Gap::Core::igMetaObjectList::getClassTypeLazy();
        field->_construct = 1;
        ((Gap::Core::igMetaField *)field)->validate();
        ((Gap::Core::igObjectList *)fieldList)->append((Gap::Core::igObject *)field);
        ((::igObject *)field)->release();
    }
    {
        igObjectRefMetaField *field = (igObjectRefMetaField *)Gap::Core::igObjectRefMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_itemName");
            ((Gap::Core::igMetaField *)field)->setFieldName((void **)&name.p);
        }
        ((Gap::Core::igMetaField *)field)->_offset = 8;
        field->_metaObject = (int)Gap::Core::igStringRefList::getClassTypeLazy();
        field->_construct = 1;
        ((Gap::Core::igMetaField *)field)->validate();
        ((Gap::Core::igObjectList *)fieldList)->append((Gap::Core::igObject *)field);
        ((::igObject *)field)->release();
    }
    igMetaObject_EnsureRegistered();
    Gap::Core::igMetaObjectList::arkRegister();
    Gap::Core::igStringRefList::arkRegister();
}
}
}
