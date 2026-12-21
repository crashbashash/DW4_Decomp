namespace Gap {
namespace Bec {

igMetaObject *beCriAcxData::_Meta;

igMetaObject *beCriAcxData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriAcxData::retrieveVTablePointer()
{
    beCriAcxData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCriAcxData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCriAcxData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBinDataObject::arkRegisterInternal,
        Gap::Bec::beBinDataObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCriAcxData",
        sizeof(beCriAcxData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

