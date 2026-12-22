namespace Gap {
namespace Bec {

igMetaObject *beSvPlatDataXbox::_Meta;
igMetaField *beSvPlatDataXbox::k_connectMax;
igMetaField *beSvPlatDataXbox::k_imageSize;
igMetaField *beSvPlatDataXbox::k_image;
igMetaField *beSvPlatDataXbox::k_saveDataSize;
igMetaField *beSvPlatDataXbox::k_dataOffSet;

igMetaObject *beSvPlatDataXbox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvPlatDataXbox::retrieveVTablePointer()
{
    beSvPlatDataXbox temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvPlatDataXbox::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvPlatDataXbox::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beXboxImage24k::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSvPlatBaseData::arkRegisterInternal,
        Gap::Bec::beSvPlatBaseData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvPlatDataXbox",
        sizeof(beSvPlatDataXbox),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvPlatDataXbox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool };
    static const char *names[] = { "_imageSize", "_image", "_saveDataSize", "_dataOffSet" };
    static igMetaField **enumStorage[] = { &k_imageSize, &k_image, &k_saveDataSize, &k_dataOffSet };
    static int offsets[] = { 32, 36, 40, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_FindFieldByName(metaObject, "_connectMax");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igIntMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault(9);
        metaField->_externalEnumStorage = (int)&k_connectMax;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beXboxImage24k::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_num = 2;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

