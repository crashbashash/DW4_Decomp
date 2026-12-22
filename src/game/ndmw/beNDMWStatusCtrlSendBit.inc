namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlSendBit::_Meta;
igMetaField *beNDMWStatusCtrlSendBit::k_editBit;
igMetaField *beNDMWStatusCtrlSendBit::k_editMax;
igMetaField *beNDMWStatusCtrlSendBit::k_playerNoList;
igMetaField *beNDMWStatusCtrlSendBit::k_receipt;

beNDMWStatusCtrlSendBit *beNDMWStatusCtrlSendBit::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlSendBit *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusCtrlSendBit::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlSendBit::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlSendBit",
        sizeof(beNDMWStatusCtrlSendBit),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlSendBit::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_editBit", "_editMax", "_playerNoList", "_receipt" };
    static igMetaField **enumStorage[] = { &k_editBit, &k_editMax, &k_playerNoList, &k_receipt };
    static int offsets[] = { 84, 88, 92, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

