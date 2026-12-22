static const char *g_igPsx2Image_contextTrackableNames[] = {
    "TRACK_PROJECTION_MODELVIEW", "TRACK_PROJECTION", "TRACK_MODELVIEW", "TRACK_TEXTURE_0",
    "TRACK_TEXTURE_1", "TRACK_TEXTURE_2", "TRACK_TEXTURE_3", "TRACK_TEXTURE_4",
    "TRACK_TEXTURE_5", "TRACK_TEXTURE_6", "TRACK_TEXTURE_7", "TRACK_VERTEX_BLEND_0",
    "TRACK_VERTEX_BLEND_1", "TRACK_VERTEX_BLEND_2", "TRACK_VERTEX_BLEND_3", "TRACK_VERTEX_BLEND_MATRICES",
    "TRACK_DIRECTIONAL_LIGHT_BUNDLE", "TRACK_POINT_LIGHT_BUNDLE", "TRACK_AMBIENT_LIGHT", "TRACK_DIRECTIONAL_LIGHT_BUNDLE_WORLD",
    "TRACK_POINT_LIGHT_BUNDLE_WORLD", "TRACK_TRACKABLE_COUNT",
};

static int g_igPsx2Image_contextTrackableValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
};

igMetaEnum *g_igPsx2Image_contextTrackableMetaEnum;

int CONTEXT_TRACKABLE_GetMetaEnum(void) {
    if (g_igPsx2Image_contextTrackableMetaEnum == 0) {
        g_igPsx2Image_contextTrackableMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("CONTEXT_TRACKABLE", g_igPsx2Image_contextTrackableNames, g_igPsx2Image_contextTrackableValues, 22);
    }
    return (int)g_igPsx2Image_contextTrackableMetaEnum;
}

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
        igMetaField *field = (igMetaField *)Gap::Core::igEnumMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
