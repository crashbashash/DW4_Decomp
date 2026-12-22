namespace Gap {
namespace Core {

igMetaObject *igDependencyMetaField::_Meta;
igDependencyMetaField *igDependencyMetaField::_MetaField;

igMetaObject *igDependencyMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDependencyMetaField::retrieveVTablePointer()
{
    igDependencyMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igDependencyMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDependencyMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igCompoundMetaField::arkRegisterInternal,
        Gap::Core::igCompoundMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDependencyMetaField",
        sizeof(igDependencyMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igDependencyMetaField::arkRegisterMetaValidate()
{
    igDependencyMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igDependencyMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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

igDependencyMetaField *igDependencyMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}

unsigned short igDependencyMetaField::computeSize()
{
    return sizeof(igDependency);
}

void igDependencyMetaField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}
}
}

StringPool *g_stringPool;

namespace Gap {
namespace Core {

void igDependencyMetaField::arkRegisterCompoundFields(igMetaFieldList *fieldList)
{
    {
        igMetaField *field = igRawRefMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_before");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = offsetof(igDependency, _before);
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = igRawRefMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_after");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = offsetof(igDependency, _after);
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
}
}
}

