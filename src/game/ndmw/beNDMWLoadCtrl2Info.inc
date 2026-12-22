namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadCtrl2Info::_Meta;
igMetaField *beNDMWLoadCtrl2Info::k_nameSelList;

igMetaObject *beNDMWLoadCtrl2Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadCtrl2Info::retrieveVTablePointer()
{
    beNDMWLoadCtrl2Info temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadCtrl2Info::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadCtrl2Info::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igObjectList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadCtrl2Info",
        sizeof(beNDMWLoadCtrl2Info),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadCtrl2Info::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_nameSelList" };
    static igMetaField **enumStorage[] = { &k_nameSelList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igObjectList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

