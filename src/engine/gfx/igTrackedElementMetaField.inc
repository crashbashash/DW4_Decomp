namespace Gap {
namespace Gfx {

igMetaObject *igTrackedElementMetaField::_Meta;

igMetaObject *igTrackedElementMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTrackedElementMetaField::retrieveVTablePointer()
{
    igTrackedElementMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
void igTrackedElementMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igTrackedElementMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igCompoundMetaField::arkRegisterInternal,
        Gap::Core::igCompoundMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igTrackedElementMetaField",
        sizeof(igTrackedElementMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
igTrackedElementMetaField *igTrackedElementMetaField::_MetaField;

void igTrackedElementMetaField::arkRegisterMetaValidate()
{
    igTrackedElementMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igTrackedElementMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

unsigned short igTrackedElementMetaField::computeSize()
{
    return sizeof(igTrackedElement);
}

void igTrackedElementMetaField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}

void igTrackedElementMetaField::arkRegisterCompoundFields(igMetaFieldList *fieldList)
{
    {
        igMetaField *field = (igMetaField *)igEnumMetaField_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("which");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 0;
        ((igEnumMetaField *)field)->_getMetaEnumFunction = (int)CONTEXT_TRACKABLE_GetMetaEnum;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Core::igIntMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("place");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 4;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = (igMetaField *)Gap::Core::igIntMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("arg0");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = 8;
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
}
}
}

