namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSubMenu::_Meta;
igMetaField *beNDMWStatusSubMenu::k_selectDevice;
igMetaField *beNDMWStatusSubMenu::k_deviceFolderList;
igMetaField *beNDMWStatusSubMenu::k_receipt;
igMetaField *beNDMWStatusSubMenu::k_playerNoList;
igMetaField *beNDMWStatusSubMenu::k_playerDeviceCnt;

beNDMWStatusSubMenu *beNDMWStatusSubMenu::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSubMenu *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusSubMenu::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSubMenu::retrieveVTablePointer()
{
    beNDMWStatusSubMenu temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWStatusSubMenu::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSubMenu::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWWindowCtrl::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSubMenu",
        sizeof(beNDMWStatusSubMenu),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusSubMenu::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_selectDevice", "_deviceFolderList", "_receipt", "_playerNoList", "_playerDeviceCnt" };
    static igMetaField **enumStorage[] = { &k_selectDevice, &k_deviceFolderList, &k_receipt, &k_playerNoList, &k_playerDeviceCnt };
    static int offsets[] = { 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWWindowCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

