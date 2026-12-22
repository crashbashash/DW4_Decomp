namespace Gap {
namespace Core {

igMetaObject *igMetaFieldInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaFieldInfo::retrieveVTablePointer()
{
    igMetaFieldInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMetaFieldInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMetaFieldInfo::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igInfo::arkRegisterInternal,
        Gap::Core::igInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMetaFieldInfo",
        sizeof(igMetaFieldInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

static const char *g_igMetaField_resetTypeNames[] = {
    "kResetByValue", "kResetByValueShallow", "kResetByReference", "kResetByNoReset",
};
static int g_igMetaField_resetTypeValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Core {

igMetaEnum *igMetaField::getResetTypeMetaEnum() {
    if (ResetType_Meta == 0) {
        ResetType_Meta = igMetaEnum::createMetaEnum("ResetType", g_igMetaField_resetTypeNames, g_igMetaField_resetTypeValues, 4);
    }
    return ResetType_Meta;
}
}
}

