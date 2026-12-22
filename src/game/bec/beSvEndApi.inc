namespace Gap {
namespace Bec {

igMetaObject *beSvEndApi::_Meta;
igMetaField *beSvEndApi::k_orderType;

beSvEndApi *beSvEndApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvEndApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvEndApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvEndApi::retrieveVTablePointer()
{
    beSvEndApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvEndApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvEndApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvEndApi",
        sizeof(beSvEndApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvEndApi::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_FindFieldByName(metaObject, "_orderType");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igIntMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault(11);
        metaField->_externalEnumStorage = (int)&k_orderType;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
}
}
}

