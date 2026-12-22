namespace Gap {
namespace Bec {

igMetaObject *beMessengerGroup::_Meta;
igMetaField *beMessengerGroup::k_infoNameList;
igMetaField *beMessengerGroup::k_ramNoList;
igMetaField *beMessengerGroup::k_ramList;

beMessengerGroup *beMessengerGroup::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beMessengerGroup *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beMessengerGroup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerGroup::retrieveVTablePointer()
{
    beMessengerGroup temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMessengerGroup::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMessengerGroup::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igStringRefList::arkRegister, Gap::Core::igIntList::arkRegister, Gap::Bec::beBaseInfoRamList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMessengerGroup",
        sizeof(beMessengerGroup),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessengerGroup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoNameList", "_ramNoList", "_ramList" };
    static igMetaField **enumStorage[] = { &k_infoNameList, &k_ramNoList, &k_ramList };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beBaseInfoRamList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

