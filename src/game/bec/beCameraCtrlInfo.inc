namespace Gap {
namespace Bec {

igMetaObject *beCameraCtrlInfo::_Meta;
igMetaField *beCameraCtrlInfo::k_data;

igMetaObject *beCameraCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCameraCtrlInfo::retrieveVTablePointer()
{
    beCameraCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCameraCtrlInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCameraCtrlInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igObject::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCameraCtrlInfo",
        sizeof(beCameraCtrlInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCameraCtrlInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_data" };
    static igMetaField **enumStorage[] = { &k_data };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igObject::getClassMeta();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

