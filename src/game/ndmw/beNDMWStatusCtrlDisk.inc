namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlDisk::_Meta;
igMetaField *beNDMWStatusCtrlDisk::k_cursor;
igMetaField *beNDMWStatusCtrlDisk::k_playerNoList;
igMetaField *beNDMWStatusCtrlDisk::k_receipt;
igMetaField *beNDMWStatusCtrlDisk::k_diskList;
igMetaField *beNDMWStatusCtrlDisk::k_sendDisk;
igMetaField *beNDMWStatusCtrlDisk::k_sendMax;

beNDMWStatusCtrlDisk *beNDMWStatusCtrlDisk::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlDisk *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusCtrlDisk::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlDisk::retrieveVTablePointer()
{
    beNDMWStatusCtrlDisk temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWStatusCtrlDisk::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlDisk::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, beNDMWItemBaseList::arkRegister, beNDMWItemDisk::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlDisk",
        sizeof(beNDMWStatusCtrlDisk),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlDisk::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_cursor", "_playerNoList", "_receipt", "_diskList", "_sendDisk", "_sendMax" };
    static igMetaField **enumStorage[] = { &k_cursor, &k_playerNoList, &k_receipt, &k_diskList, &k_sendDisk, &k_sendMax };
    static int offsets[] = { 84, 88, 92, 96, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNDMWItemDisk::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

