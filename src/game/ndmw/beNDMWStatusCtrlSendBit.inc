namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlSendBit::_Meta;
igMetaField *beNDMWStatusCtrlSendBit::k_editBit;
igMetaField *beNDMWStatusCtrlSendBit::k_editMax;
igMetaField *beNDMWStatusCtrlSendBit::k_playerNoList;
igMetaField *beNDMWStatusCtrlSendBit::k_receipt;

beNDMWStatusCtrlSendBit *beNDMWStatusCtrlSendBit::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlSendBit *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusCtrlSendBit::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlSendBit::retrieveVTablePointer()
{
    beNDMWStatusCtrlSendBit temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusCtrlSendBit::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusCtrlSendBit::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusCtrlSendBit",
        sizeof(beNDMWStatusCtrlSendBit),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlSendBit::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_editBit", "_editMax", "_playerNoList", "_receipt" };
    static igMetaField **enumStorage[] = { &k_editBit, &k_editMax, &k_playerNoList, &k_receipt };
    static int offsets[] = { 84, 88, 92, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

