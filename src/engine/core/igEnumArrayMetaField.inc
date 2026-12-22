namespace Gap {
namespace Core {

igMetaObject *igEnumArrayMetaField::_Meta;
igEnumArrayMetaField *igEnumArrayMetaField::_MetaField;
igMetaField *igEnumArrayMetaField::k_num;

igMetaEnum *igDriverDatabase::SECTION_OVERRIDE_MODE_Meta;
}
}

namespace Gap {
namespace Core {

igEnumArrayMetaField *igEnumArrayMetaField::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igEnumArrayMetaField *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igEnumArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnumArrayMetaField::retrieveVTablePointer()
{
    igEnumArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igEnumArrayMetaField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igEnumArrayMetaField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igEnumMetaField::arkRegisterInternal,
        Gap::Core::igEnumMetaField::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igEnumArrayMetaField",
        sizeof(igEnumArrayMetaField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEnumArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igEnumArrayMetaField::arkRegisterMetaValidate()
{
    igEnumArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igEnumArrayMetaField *)igMetaObject_CreateInstance(_Meta, Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
}
}

