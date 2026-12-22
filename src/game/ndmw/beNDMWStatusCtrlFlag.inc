namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlFlag::_Meta;
igMetaField *beNDMWStatusCtrlFlag::k_impItems;

beNDMWStatusCtrlFlag *beNDMWStatusCtrlFlag::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlFlag *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusCtrlFlag::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlFlag::retrieveVTablePointer()
{
    beNDMWStatusCtrlFlag temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusCtrlFlag::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlFlag::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlFlag",
        sizeof(beNDMWStatusCtrlFlag),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlFlag::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_impItems" };
    static igMetaField **enumStorage[] = { &k_impItems };
    static int offsets[] = { 84 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

