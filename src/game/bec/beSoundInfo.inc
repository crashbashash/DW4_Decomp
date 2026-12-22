namespace Gap {
namespace Bec {

igMetaObject *beSoundInfo::_Meta;
igMetaField *beSoundInfo::k_fnameList;
igMetaField *beSoundInfo::k_dataType;
igMetaField *beSoundInfo::k_baseVolume;
igMetaField *beSoundInfo::k_sndfVolume;

igMetaObject *beSoundInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSoundInfo::retrieveVTablePointer()
{
    beSoundInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSoundInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSoundInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSoundInfo",
        sizeof(beSoundInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSoundInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_fnameList", "_dataType", "_baseVolume", "_sndfVolume" };
    static igMetaField **enumStorage[] = { &k_fnameList, &k_dataType, &k_baseVolume, &k_sndfVolume };
    static int offsets[] = { 28, 32, 36, 38 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igNamedObjectList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

